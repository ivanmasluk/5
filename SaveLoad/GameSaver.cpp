#include "GameSaver.h"
#include "FileValidator.h"
#include "GameMemento.h"
#include <fstream>
#include <iostream>
#include <sstream>

bool GameSaver::save(const GameEngine& engine, const std::string& filename) {
    GameMemento memento = engine.createMemento();

    std::ostringstream body;
    body << "UNITS " << memento.units().size() << "\n";
    for (const auto& u : memento.units()) {
        body << u.id << ' ' << u.type << ' ' << u.health << ' ' << u.maxHealth << ' '
             << u.attack << ' ' << u.armor << ' ' << u.x << ' ' << u.y << ' '
             << u.baseSpeed << ' ' << u.moveProgress << ' ' << u.terrainDefenseBonus << "\n";
    }

    const BaseData& b = memento.base();
    body << "BASE " << b.x << ' ' << b.y << ' ' << b.health << ' ' << b.defenseLevel << ' '
         << b.maxUnits << ' ' << b.livingUnits << ' ' << b.resources << ' '
         << b.wood << ' ' << b.metal << ' ' << b.energy << "\n";

    body << "ALLOCATED " << b.allocated.size() << "\n";
    for (const auto& item : b.allocated) {
        body << item.first << ' ' << item.second << "\n";
    }

    body << "BUILDINGS " << b.buildings.size() << "\n";
    for (const auto& bd : b.buildings) {
        body << bd.id << ' ' << bd.type << ' ' << bd.health << ' ' << bd.x << ' ' << bd.y << ' '
             << bd.buildProgress << ' ' << (bd.completed ? 1 : 0) << "\n";
    }

    const MapData& m = memento.map();
    body << "MAP " << m.width << ' ' << m.height << "\n";
    for (int y = 0; y < m.height; ++y) {
        for (int x = 0; x < m.width; ++x) {
            body << m.terrainTypes[y * m.width + x];
            if (x + 1 < m.width) {
                body << ' ';
            }
        }
        body << "\n";
    }

    body << "NEUTRALS " << memento.neutrals().size() << "\n";
    for (const auto& n : memento.neutrals()) {
        body << n.type << ' ' << n.x << ' ' << n.y << ' '
             << (n.isUsed ? 1 : 0) << ' ' << n.charges << "\n";
    }

    const GameProgressData& p = memento.progress();
    body << "PROGRESS " << (p.currentResearch.empty() ? "-" : p.currentResearch)
         << ' ' << p.researchTurnsLeft << ' ' << p.turnNumber << "\n";

    body << "QUEUE " << p.productionQueue.size() << "\n";
    for (const auto& item : p.productionQueue) {
        body << item << "\n";
    }

    body << "MISSIONS " << p.activeMissions.size() << "\n";
    for (const auto& item : p.activeMissions) {
        body << item << "\n";
    }

    const std::string bodyText = body.str();
    const unsigned int checksum = FileValidator::computeXorChecksum(bodyText);

    std::ofstream out(filename, std::ios::out | std::ios::trunc);
    if (!out.is_open()) {
        std::cerr << "[GameSaver] Не удалось открыть файл для записи: " << filename << "\n";
        return false;
    }

    out << FileValidator::kSignature << "\n";
    out << FileValidator::kVersion << "\n";
    out << "BODY\n";
    out << bodyText;
    out << "CHECKSUM " << checksum << "\n";
    out.flush();

    if (!out.good()) {
        std::cerr << "[GameSaver] Ошибка записи файла: " << filename << "\n";
        return false;
    }

    return true;
}
