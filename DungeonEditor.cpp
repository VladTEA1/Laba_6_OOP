#include "DungeonEditor.h"
#include "Observer.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iomanip>

DungeonEditor::DungeonEditor() 
    : factory(NPCFactory::getInstance()), saveFilename("dungeon_save.txt") {}

bool DungeonEditor::addNPC(const std::string& type, const std::string& name, int x, int y) {
    if (!isNameUnique(name)) {
        std::cerr << "Error: NPC with name '" << name << "' already exists!" << std::endl;
        return false;
    }
    
    if (x <= 0 || x > 500 || y <= 0 || y > 500) {
        std::cerr << "Error: Coordinates must be in range (0, 500]" << std::endl;
        return false;
    }
    
    try {
        auto npc = factory.createNPC(type, name, x, y);
        npcs.push_back(std::move(npc));
        
        Observer::getInstance().notifyEvent(
            "Added " + type + " '" + name + "' at position (" + 
            std::to_string(x) + ", " + std::to_string(y) + ")"
        );
        
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Error creating NPC: " << e.what() << std::endl;
        return false;
    }
}

bool DungeonEditor::removeNPC(const std::string& name) {
    auto it = std::remove_if(npcs.begin(), npcs.end(),
        [&name](const std::unique_ptr<NPC>& npc) {
            return npc->getName() == name;
        });
    
    if (it != npcs.end()) {
        npcs.erase(it, npcs.end());
        Observer::getInstance().notifyEvent("Removed NPC '" + name + "'");
        return true;
    }
    
    std::cerr << "Error: NPC '" << name << "' not found!" << std::endl;
    return false;
}

bool DungeonEditor::healNPC(const std::string& name, int amount) {
    NPC* npc = findNPC(name);
    if (!npc) {
        std::cerr << "Error: NPC '" << name << "' not found!" << std::endl;
        return false;
    }
    
    if (!npc->isAlive()) {
        std::cerr << "Error: NPC '" << name << "' is dead!" << std::endl;
        return false;
    }
    
    npc->heal(amount);
    Observer::getInstance().notifyEvent(
        "NPC '" + name + "' healed for " + std::to_string(amount) + " HP"
    );
    
    return true;
}

bool DungeonEditor::saveToFile(const std::string& filename) {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open file for writing!" << std::endl;
        return false;
    }
    
    for (const auto& npc : npcs) {
        file << factory.toString(*npc) << " " << npc->getHealth() << "\n";
    }
    
    file.close();
    Observer::getInstance().notifyEvent("Data saved to " + filename);
    return true;
}

bool DungeonEditor::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open file for reading!" << std::endl;
        return false;
    }
    
    npcs.clear();
    std::string line;
    
    while (std::getline(file, line)) {
        if (!line.empty()) {
            try {
                std::istringstream iss(line);
                std::string type, name;
                int x, y, health;
                
                if (iss >> type >> name >> x >> y >> health) {
                    auto npc = factory.createNPC(type, name, x, y);
                    // Устанавливаем здоровье
                    if (health < 100) {
                        int damage = 100 - health;
                        for (int i = 0; i < damage; i++) {
                            npc->takeDamage(1);
                        }
                    }
                    npcs.push_back(std::move(npc));
                }
            } catch (const std::exception& e) {
                std::cerr << "Error loading NPC: " << e.what() << std::endl;
            }
        }
    }
    
    file.close();
    Observer::getInstance().notifyEvent("Data loaded from " + filename);
    return true;
}

void DungeonEditor::printAll() const {
    std::cout << "\n=== All NPCs (" << npcs.size() << ") ===\n";
    for (const auto& npc : npcs) {
        npc->print();
        std::cout << std::endl;
    }
    std::cout << "================================\n";
}

void DungeonEditor::printAlive() const {
    std::cout << "\n=== Alive NPCs (" << getAliveCount() << ") ===\n";
    for (const auto& npc : npcs) {
        if (npc->isAlive()) {
            npc->print();
            std::cout << std::endl;
        }
    }
    std::cout << "==================================\n";
}

void DungeonEditor::printStatistics() const {
    size_t druids = 0, robbers = 0, werewolves = 0;
    size_t aliveDruids = 0, aliveRobbers = 0, aliveWerewolves = 0;
    
    for (const auto& npc : npcs) {
        std::string type = npc->getType();
        if (type == "Druid") {
            druids++;
            if (npc->isAlive()) aliveDruids++;
        } else if (type == "Robber") {
            robbers++;
            if (npc->isAlive()) aliveRobbers++;
        } else if (type == "Werewolf") {
            werewolves++;
            if (npc->isAlive()) aliveWerewolves++;
        }
    }
    
    std::cout << "\n=== Statistics ===\n";
    std::cout << "Druids: " << aliveDruids << "/" << druids << " alive\n";
    std::cout << "Robbers: " << aliveRobbers << "/" << robbers << " alive\n";
    std::cout << "Werewolves: " << aliveWerewolves << "/" << werewolves << " alive\n";
    std::cout << "Total: " << getAliveCount() << "/" << npcs.size() << " alive\n";
    std::cout << "==================\n";
}

void DungeonEditor::setBattleRange(double range) {
    try {
        battleManager.setBattleRange(range);
        Observer::getInstance().notifyEvent(
            "Attack range set to: " + std::to_string(range) + "m"
        );
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
    }
}

void DungeonEditor::startMassBattle() {
    Observer::getInstance().notifyEvent("Starting mass battle...");
    battleManager.massBattle(npcs);
}

void DungeonEditor::startTournamentBattle() {
    Observer::getInstance().notifyEvent("Starting tournament...");
    battleManager.tournamentBattle(npcs);
}

void DungeonEditor::duel(const std::string& name1, const std::string& name2) {
    NPC* npc1 = findNPC(name1);
    NPC* npc2 = findNPC(name2);
    
    if (!npc1 || !npc2) {
        std::cerr << "Error: One of NPCs not found!" << std::endl;
        return;
    }
    
    Observer::getInstance().notifyEvent(
        "DUEL: " + name1 + " vs " + name2
    );
    
    battleManager.fight(*npc1, *npc2);
    if (npc2->isAlive()) {
        battleManager.fight(*npc2, *npc1);
    }
    
    // Remove dead NPCs
    auto it = std::remove_if(npcs.begin(), npcs.end(),
        [](const std::unique_ptr<NPC>& npc) {
            return !npc->isAlive();
        });
    npcs.erase(it, npcs.end());
}

size_t DungeonEditor::getAliveCount() const {
    size_t count = 0;
    for (const auto& npc : npcs) {
        if (npc->isAlive()) count++;
    }
    return count;
}

std::vector<std::string> DungeonEditor::getNPCNames() const {
    std::vector<std::string> names;
    for (const auto& npc : npcs) {
        names.push_back(npc->getName());
    }
    return names;
}

NPC* DungeonEditor::findNPC(const std::string& name) const {
    for (const auto& npc : npcs) {
        if (npc->getName() == name) {
            return npc.get();
        }
    }
    return nullptr;
}

bool DungeonEditor::isNameUnique(const std::string& name) const {
    return findNPC(name) == nullptr;
}