#ifndef BATTLEMANAGER_H
#define BATTLEMANAGER_H

#include <vector>
#include <memory>
#include "NPC.h"
#include "BattleVisitor.h"

class BattleManager {
private:
    std::unique_ptr<BattleVisitor> visitor;
    bool isBattleInProgress;
    
public:
    BattleManager();
    
    void setBattleRange(double range);
    double getBattleRange() const;
    
    bool fight(NPC& attacker, NPC& defender);
    void massBattle(std::vector<std::unique_ptr<NPC>>& npcs);
    void tournamentBattle(std::vector<std::unique_ptr<NPC>>& npcs);
    
    bool isBattleActive() const { return isBattleInProgress; }
    
private:
    void cleanupDeadNPCs(std::vector<std::unique_ptr<NPC>>& npcs);
};

#endif