#include "BattleManager.h"
#include "Observer.h"
#include <algorithm>
#include <random>
#include <iostream>

BattleManager::BattleManager() 
    : visitor(std::make_unique<CombatVisitor>(50.0)), isBattleInProgress(false) {}

void BattleManager::setBattleRange(double range) {
    if (range <= 0) {
        throw std::invalid_argument("Battle range must be positive");
    }
    visitor->setBattleRange(range);
}

double BattleManager::getBattleRange() const {
    return visitor->getBattleRange();
}

bool BattleManager::fight(NPC& attacker, NPC& defender) {
    if (!attacker.isAlive() || !defender.isAlive()) {
        return false;
    }
    
    if (attacker.distanceTo(defender) > visitor->getBattleRange()) {
        Observer::getInstance().notifyEvent(
            attacker.getName() + " too far from " + defender.getName() + 
            " (" + std::to_string(static_cast<int>(attacker.distanceTo(defender))) + "m)"
        );
        return false;
    }
    
    Observer::getInstance().notifyEvent(
        attacker.getName() + " attacks " + defender.getName()
    );
    
    attacker.accept(*visitor, defender);
    
    return true;
}

void BattleManager::massBattle(std::vector<std::unique_ptr<NPC>>& npcs) {
    if (npcs.empty()) {
        Observer::getInstance().notifyEvent("No NPCs for battle!");
        return;
    }
    
    isBattleInProgress = true;
    Observer::getInstance().notifyEvent("Mass battle started!");
    
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(npcs.begin(), npcs.end(), g);
    
    bool anyBattleOccurred = false;
    size_t battleCount = 0;
    
    for (size_t i = 0; i < npcs.size(); ++i) {
        if (!npcs[i]->isAlive()) continue;
        
        for (size_t j = 0; j < npcs.size(); ++j) {
            if (i == j || !npcs[j]->isAlive()) continue;
            
            if (fight(*npcs[i], *npcs[j])) {
                anyBattleOccurred = true;
                battleCount++;
                
                // Counterattack if defender survived
                if (npcs[j]->isAlive()) {
                    fight(*npcs[j], *npcs[i]);
                }
            }
        }
    }
    
    if (!anyBattleOccurred) {
        Observer::getInstance().notifyEvent("No NPC could attack (too far)");
    } else {
        Observer::getInstance().notifyEvent(
            battleCount + " battles occurred"
        );
    }
    
    cleanupDeadNPCs(npcs);
    Observer::getInstance().notifyEvent("Mass battle ended!");
    isBattleInProgress = false;
}

void BattleManager::tournamentBattle(std::vector<std::unique_ptr<NPC>>& npcs) {
    if (npcs.size() < 2) {
        Observer::getInstance().notifyEvent("Need at least 2 NPCs for tournament");
        return;
    }
    
    isBattleInProgress = true;
    Observer::getInstance().notifyEvent(
        "Tournament started! Participants: " + std::to_string(npcs.size())
    );
    
    int round = 1;
    while (npcs.size() > 1) {
        size_t aliveCount = 0;
        for (const auto& npc : npcs) {
            if (npc->isAlive()) aliveCount++;
        }
        
        if (aliveCount < 2) break;
        
        Observer::getInstance().notifyEvent(
            "Round " + std::to_string(round) + 
            " | Alive fighters: " + std::to_string(aliveCount)
        );
        
        for (size_t i = 0; i < npcs.size() - 1; i += 2) {
            if (i + 1 >= npcs.size()) break;
            
            if (npcs[i]->isAlive() && npcs[i + 1]->isAlive()) {
                fight(*npcs[i], *npcs[i + 1]);
                if (npcs[i + 1]->isAlive()) {
                    fight(*npcs[i + 1], *npcs[i]);
                }
            }
        }
        
        cleanupDeadNPCs(npcs);
        round++;
    }
    
    // Find winner
    for (const auto& npc : npcs) {
        if (npc->isAlive()) {
            Observer::getInstance().notifyEvent(
                "🏆 Tournament winner: " + npc->getName() + 
                " (" + npc->getType() + ")"
            );
            break;
        }
    }
    
    Observer::getInstance().notifyEvent("Tournament ended!");
    isBattleInProgress = false;
}

void BattleManager::cleanupDeadNPCs(std::vector<std::unique_ptr<NPC>>& npcs) {
    auto it = std::remove_if(npcs.begin(), npcs.end(),
        [](const std::unique_ptr<NPC>& npc) {
            return !npc->isAlive();
        });
    
    size_t removedCount = std::distance(it, npcs.end());
    npcs.erase(it, npcs.end());
    
    if (removedCount > 0) {
        Observer::getInstance().notifyEvent(
            "Removed " + std::to_string(removedCount) + " dead NPCs"
        );
    }
}