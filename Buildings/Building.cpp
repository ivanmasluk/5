#include "Building.h"

Building::Building(int id, const std::string& type, int health, int x, int y)
    : id_(id),
      type_(type),
      health_(health),
      x_(x),
      y_(y),
      buildProgress_(100),
      completed_(true) {
}

int Building::getId() const {
    return id_;
}

const std::string& Building::getType() const {
    return type_;
}

int Building::getHealth() const {
    return health_;
}

int Building::getX() const {
    return x_;
}

int Building::getY() const {
    return y_;
}

int Building::getBuildProgress() const {
    return buildProgress_;
}

bool Building::isCompleted() const {
    return completed_;
}

void Building::update() {
}

bool Building::canProduce() const {
    return completed_;
}

void Building::setHealth(int health) {
    if (health < 0) {
        health = 0;
    }
    health_ = health;
}

void Building::setBuildProgress(int progress) {
    if (progress < 0) {
        progress = 0;
    }
    if (progress > 100) {
        progress = 100;
    }
    buildProgress_ = progress;
}

void Building::setCompleted(bool completed) {
    completed_ = completed;
}
