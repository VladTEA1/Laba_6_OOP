#include "NPC.h"
#include "BattleVisitor.h"
#include <iostream>
#include <cmath>

NPC::NPC(const std::string& name, int x, int y) 
    : name(name), x(x), y(y), health(100), alive(true) {
    if (x <= 0 || x > 500 || y <= 0 || y > 500) {
        throw std::invalid_argument("Coordinates must be in range (0, 500]");
    }
}

void NPC::takeDamage(int damage) {
    health -= damage;
    if (health <= 0) {
        health = 0;
        alive = false;
    }
}

void NPC::heal(int amount) {
    health += amount;
    if (health > 100) health = 100;
    if (health > 0) alive = true;
}

void NPC::kill() {
    health = 0;
    alive = false;
}

double NPC::distanceTo(const NPC& other) const {
    int dx = x - other.x;
    int dy = y - other.y;
    return std::sqrt(dx * dx + dy * dy);
}

void NPC::print() const {
    std::cout << getType() << " '" << name 
              << "' at (" << x << "," << y 
              << ") HP: " << health 
              << " [" << (alive ? "ALIVE" : "DEAD") << "]";
}

Druid::Druid(const std::string& name, int x, int y) : NPC(name, x, y) {}

std::string Druid::getType() const { return "Druid"; }

void Druid::accept(BattleVisitor& visitor, NPC& other) {
    visitor.visit(*this, other);
}

int Druid::getAttackPower() const { return 25; }
int Druid::getDefense() const { return 8; }

std::string Druid::getKillMessage(const std::string& victimType) const {
    if (victimType == "Werewolf") {
        return "Druid " + name + " turns werewolf into a tree!";
    }
    return "Druid " + name + " attacks " + victimType + "!";
}

Robber::Robber(const std::string& name, int x, int y) : NPC(name, x, y) {}

std::string Robber::getType() const { return "Robber"; }

void Robber::accept(BattleVisitor& visitor, NPC& other) {
    visitor.visit(*this, other);
}

int Robber::getAttackPower() const { return 30; }
int Robber::getDefense() const { return 5; }

std::string Robber::getKillMessage(const std::string& victimType) const {
    if (victimType == "Druid") {
        return "Robber " + name + " robs and kills druid!";
    }
    return "Robber " + name + " attacks " + victimType + "!";
}

Werewolf::Werewolf(const std::string& name, int x, int y) : NPC(name, x, y) {}

std::string Werewolf::getType() const { return "Werewolf"; }

void Werewolf::accept(BattleVisitor& visitor, NPC& other) {
    visitor.visit(*this, other);
}

int Werewolf::getAttackPower() const { return 35; }
int Werewolf::getDefense() const { return 10; }

std::string Werewolf::getKillMessage(const std::string& victimType) const {
    if (victimType == "Robber") {
        return "Werewolf " + name + " tears robber apart!";
    }
    return "Werewolf " + name + " attacks " + victimType + "!";
}