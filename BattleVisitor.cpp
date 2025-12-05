#include "BattleVisitor.h"
#include "Observer.h"
#include <iostream>
#include <random>

CombatVisitor::CombatVisitor(double range) : battleRange(range) {}

bool CombatVisitor::canAttack(const NPC& attacker, const NPC& defender) const {
    return attacker.isAlive() && defender.isAlive() &&
           attacker.distanceTo(defender) <= battleRange;
}

void CombatVisitor::visit(Druid& attacker, NPC& defender) {
    if (!canAttack(attacker, defender)) return;
    
    int damage = attacker.getAttackPower();
    if (defender.getType() == "Werewolf") {
        damage *= 2;
        defender.takeDamage(damage);
        if (!defender.isAlive()) {
            Observer::getInstance().notifyKill(
                attacker.getType(), attacker.getName(),
                defender.getType(), defender.getName(),
                attacker.getKillMessage(defender.getType())
            );
        }
    } else {
        defender.takeDamage(damage);
    }
}

void CombatVisitor::visit(Robber& attacker, NPC& defender) {
    if (!canAttack(attacker, defender)) return;
    
    int damage = attacker.getAttackPower();
    if (defender.getType() == "Druid") {
        damage *= 2;
        defender.takeDamage(damage);
        if (!defender.isAlive()) {
            Observer::getInstance().notifyKill(
                attacker.getType(), attacker.getName(),
                defender.getType(), defender.getName(),
                attacker.getKillMessage(defender.getType())
            );
        }
    } else {
        defender.takeDamage(damage);
    }
}

void CombatVisitor::visit(Werewolf& attacker, NPC& defender) {
    if (!canAttack(attacker, defender)) return;
    
    int damage = attacker.getAttackPower();
    if (defender.getType() == "Robber") {
        damage *= 2;
        defender.takeDamage(damage);
        if (!defender.isAlive()) {
            Observer::getInstance().notifyKill(
                attacker.getType(), attacker.getName(),
                defender.getType(), defender.getName(),
                attacker.getKillMessage(defender.getType())
            );
        }
    } else {
        defender.takeDamage(damage);
    }
}