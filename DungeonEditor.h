#ifndef DUNGEONEDITOR_H
#define DUNGEONEDITOR_H

#include <vector>
#include <memory>
#include <string>
#include "NPC.h"
#include "NPCFactory.h"
#include "BattleManager.h"

class DungeonEditor {
private:
    std::vector<std::unique_ptr<NPC>> npcs;
    NPCFactory& factory;
    BattleManager battleManager;
    std::string saveFilename;
    
public:
    DungeonEditor();
    
    bool addNPC(const std::string& type, const std::string& name, int x, int y);
    bool removeNPC(const std::string& name);
    bool healNPC(const std::string& name, int amount = 25);
    
    bool saveToFile(const std::string& filename = "dungeon_save.txt");
    bool loadFromFile(const std::string& filename = "dungeon_save.txt");
    
    void printAll() const;
    void printAlive() const;
    void printStatistics() const;
    
    void setBattleRange(double range);
    void startMassBattle();
    void startTournamentBattle();
    void duel(const std::string& name1, const std::string& name2);
    
    size_t getTotalCount() const { return npcs.size(); }
    size_t getAliveCount() const;
    std::vector<std::string> getNPCNames() const;
    
    NPC* findNPC(const std::string& name) const;
    
private:
    bool isNameUnique(const std::string& name) const;
};

#endif