#ifndef NPCFACTORY_H
#define NPCFACTORY_H

#include <memory>
#include <string>
#include <map>
#include <vector>
#include "NPC.h"

class NPCCreator {
public:
    virtual ~NPCCreator() = default;
    virtual std::unique_ptr<NPC> create(const std::string& name, int x, int y) = 0;
};

class DruidCreator : public NPCCreator {
public:
    std::unique_ptr<NPC> create(const std::string& name, int x, int y) override;
};

class RobberCreator : public NPCCreator {
public:
    std::unique_ptr<NPC> create(const std::string& name, int x, int y) override;
};

class WerewolfCreator : public NPCCreator {
public:
    std::unique_ptr<NPC> create(const std::string& name, int x, int y) override;
};

class NPCFactory {
private:
    std::map<std::string, std::unique_ptr<NPCCreator>> creators;
    static NPCFactory* instance;
    
    NPCFactory();
    
public:
    NPCFactory(const NPCFactory&) = delete;
    NPCFactory& operator=(const NPCFactory&) = delete;
    
    static NPCFactory& getInstance();
    
    std::unique_ptr<NPC> createNPC(const std::string& type, 
                                   const std::string& name, 
                                   int x, int y);
    
    std::unique_ptr<NPC> createFromString(const std::string& data);
    std::string toString(const NPC& npc) const;
    
    std::vector<std::string> getAvailableTypes() const;
};

#endif