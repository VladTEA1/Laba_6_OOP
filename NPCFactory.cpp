#include "NPCFactory.h"
#include <sstream>
#include <stdexcept>

std::unique_ptr<NPC> DruidCreator::create(const std::string& name, int x, int y) {
    return std::make_unique<Druid>(name, x, y);
}

std::unique_ptr<NPC> RobberCreator::create(const std::string& name, int x, int y) {
    return std::make_unique<Robber>(name, x, y);
}

std::unique_ptr<NPC> WerewolfCreator::create(const std::string& name, int x, int y) {
    return std::make_unique<Werewolf>(name, x, y);
}

NPCFactory* NPCFactory::instance = nullptr;

NPCFactory::NPCFactory() {
    creators["Druid"] = std::make_unique<DruidCreator>();
    creators["Robber"] = std::make_unique<RobberCreator>();
    creators["Werewolf"] = std::make_unique<WerewolfCreator>();
}

NPCFactory& NPCFactory::getInstance() {
    if (!instance) {
        instance = new NPCFactory();
    }
    return *instance;
}

std::unique_ptr<NPC> NPCFactory::createNPC(const std::string& type, 
                                          const std::string& name, 
                                          int x, int y) {
    auto it = creators.find(type);
    if (it == creators.end()) {
        throw std::invalid_argument("Unknown NPC type: " + type);
    }
    return it->second->create(name, x, y);
}

std::unique_ptr<NPC> NPCFactory::createFromString(const std::string& data) {
    std::istringstream iss(data);
    std::string type, name;
    int x, y;
    
    if (!(iss >> type >> name >> x >> y)) {
        throw std::invalid_argument("Invalid NPC data format");
    }
    
    return createNPC(type, name, x, y);
}

std::string NPCFactory::toString(const NPC& npc) const {
    std::ostringstream oss;
    oss << npc.getType() << " " 
        << npc.getName() << " " 
        << npc.getX() << " " 
        << npc.getY();
    return oss.str();
}

std::vector<std::string> NPCFactory::getAvailableTypes() const {
    std::vector<std::string> types;
    for (const auto& pair : creators) {
        types.push_back(pair.first);
    }
    return types;
}