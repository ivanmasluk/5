#include "GameLoader.h"
#include "FileValidator.h"
#include <fstream>
#include <iostream>
#include <sstream>

bool GameLoader::load(const std::string& filename, GameMemento& outMemento) {
    if (!FileValidator::validate(filename)) {
        return false;
    }

    std::ifstream in(filename);
    if (!in.is_open()) {
        std::cerr << "[GameLoader] Не удалось открыть файл: " << filename << "\n";
        return false;
    }

    std::string signature;
    int version = 0;
    std::string bodyMarker;
    if (!(in >> signature >> version >> bodyMarker)) {
        std::cerr << "[GameLoader] Ошибка чтения заголовка\n";
        return false;
    }

    GameMemento memento;
    memento.setVersion(version);

    bool hasUnits = false;
    bool hasBase = false;
    bool hasMap = false;
    bool hasNeutrals = false;
    bool hasProgress = false;

    std::string section;
    while (in >> section) {
        if (section == "CHECKSUM") {
            unsigned int sum = 0;
            if (!(in >> sum)) {
                std::cerr << "[GameLoader] Не удалось прочитать checksum\n";
                return false;
            }
            memento.setChecksum(sum);
            break;
        }

        if (section == "UNITS") {
            int count = 0;
            if (!(in >> count) || count < 0 || count > 10000) {
                std::cerr << "[GameLoader] Некорректное число юнитов\n";
                return false;
            }
            std::vector<UnitData> units;
            for (int i = 0; i < count; ++i) {
                UnitData u;
                if (!(in >> u.id >> u.type >> u.health >> u.maxHealth >> u.attack >> u.armor
                        >> u.x >> u.y >> u.baseSpeed >> u.moveProgress >> u.terrainDefenseBonus)) {
                    std::cerr << "[GameLoader] Ошибка чтения юнита\n";
                    return false;
                }
                units.push_back(u);
            }
            memento.setUnits(units);
            hasUnits = true;
            continue;
        }

        if (section == "BASE") {
            BaseData b = memento.base();
            if (!(in >> b.x >> b.y >> b.health >> b.defenseLevel >> b.maxUnits
                    >> b.livingUnits >> b.resources >> b.wood >> b.metal >> b.energy)) {
                std::cerr << "[GameLoader] Ошибка чтения BASE\n";
                return false;
            }
            memento.setBase(b);
            hasBase = true;
            continue;
        }

        if (section == "ALLOCATED") {
            int count = 0;
            if (!(in >> count) || count < 0 || count > 1000) {
                std::cerr << "[GameLoader] Некорректный ALLOCATED\n";
                return false;
            }
            BaseData b = memento.base();
            b.allocated.clear();
            for (int i = 0; i < count; ++i) {
                std::string key;
                int value = 0;
                if (!(in >> key >> value)) {
                    std::cerr << "[GameLoader] Ошибка чтения ALLOCATED\n";
                    return false;
                }
                b.allocated[key] = value;
            }
            memento.setBase(b);
            continue;
        }

        if (section == "BUILDINGS") {
            int count = 0;
            if (!(in >> count) || count < 0 || count > 1000) {
                std::cerr << "[GameLoader] Некорректное число зданий\n";
                return false;
            }
            BaseData b = memento.base();
            b.buildings.clear();
            for (int i = 0; i < count; ++i) {
                BuildingData bd;
                int completed = 0;
                if (!(in >> bd.id >> bd.type >> bd.health >> bd.x >> bd.y >> bd.buildProgress >> completed)) {
                    std::cerr << "[GameLoader] Ошибка чтения здания\n";
                    return false;
                }
                bd.completed = (completed != 0);
                b.buildings.push_back(bd);
            }
            memento.setBase(b);
            continue;
        }

        if (section == "MAP") {
            MapData m;
            if (!(in >> m.width >> m.height)) {
                std::cerr << "[GameLoader] Ошибка чтения MAP\n";
                return false;
            }
            if (m.width <= 0 || m.height <= 0 || m.width > 256 || m.height > 256) {
                std::cerr << "[GameLoader] Некорректный размер карты\n";
                return false;
            }
            m.terrainTypes.resize(static_cast<size_t>(m.width) * static_cast<size_t>(m.height));
            for (int i = 0; i < m.width * m.height; ++i) {
                if (!(in >> m.terrainTypes[i])) {
                    std::cerr << "[GameLoader] Ошибка чтения клеток карты\n";
                    return false;
                }
            }
            memento.setMap(m);
            hasMap = true;
            continue;
        }

        if (section == "NEUTRALS") {
            int count = 0;
            if (!(in >> count) || count < 0 || count > 10000) {
                std::cerr << "[GameLoader] Некорректное число нейтралов\n";
                return false;
            }
            std::vector<NeutralObjectData> neutrals;
            for (int i = 0; i < count; ++i) {
                NeutralObjectData n;
                int used = 0;
                if (!(in >> n.type >> n.x >> n.y >> used >> n.charges)) {
                    std::cerr << "[GameLoader] Ошибка чтения нейтрала\n";
                    return false;
                }
                n.isUsed = (used != 0);
                neutrals.push_back(n);
            }
            memento.setNeutrals(neutrals);
            hasNeutrals = true;
            continue;
        }

        if (section == "PROGRESS") {
            GameProgressData p = memento.progress();
            if (!(in >> p.currentResearch >> p.researchTurnsLeft >> p.turnNumber)) {
                std::cerr << "[GameLoader] Ошибка чтения PROGRESS\n";
                return false;
            }
            if (p.currentResearch == "-") {
                p.currentResearch.clear();
            }
            memento.setProgress(p);
            hasProgress = true;
            continue;
        }

        if (section == "QUEUE") {
            int count = 0;
            if (!(in >> count) || count < 0 || count > 1000) {
                std::cerr << "[GameLoader] Некорректная QUEUE\n";
                return false;
            }
            GameProgressData p = memento.progress();
            p.productionQueue.clear();
            for (int i = 0; i < count; ++i) {
                std::string item;
                if (!(in >> item)) {
                    std::cerr << "[GameLoader] Ошибка чтения QUEUE\n";
                    return false;
                }
                p.productionQueue.push_back(item);
            }
            memento.setProgress(p);
            continue;
        }

        if (section == "MISSIONS") {
            int count = 0;
            if (!(in >> count) || count < 0 || count > 1000) {
                std::cerr << "[GameLoader] Некорректные MISSIONS\n";
                return false;
            }
            GameProgressData p = memento.progress();
            p.activeMissions.clear();
            for (int i = 0; i < count; ++i) {
                std::string item;
                if (!(in >> item)) {
                    std::cerr << "[GameLoader] Ошибка чтения MISSIONS\n";
                    return false;
                }
                p.activeMissions.push_back(item);
            }
            memento.setProgress(p);
            continue;
        }

        std::cerr << "[GameLoader] Неизвестная секция: " << section << "\n";
        return false;
    }

    if (!hasUnits || !hasBase || !hasMap || !hasNeutrals || !hasProgress) {
        std::cerr << "[GameLoader] В файле отсутствуют обязательные секции\n";
        return false;
    }

    outMemento = memento;
    return true;
}
