#ifndef NPC_H
#define NPC_H

#include <string>
#include <memory>
#include <cmath>
#include <stdexcept>

class BattleVisitor;

class NPC {
protected:
    std::string name;
    int x, y;
    int health;
    bool alive;

public:
    NPC(const std::string& name, int x, int y);
    virtual ~NPC() = default;
    
    virtual std::string getType() const = 0;
    virtual void accept(BattleVisitor& visitor, NPC& other) = 0;
    virtual int getAttackPower() const = 0;
    virtual int getDefense() const = 0;
    virtual std::string getKillMessage(const std::string& victimType) const = 0;
    
    std::string getName() const { return name; }
    int getX() const { return x; }
    int getY() const { return y; }
    int getHealth() const { return health; }
    bool isAlive() const { return alive; }
    
    void takeDamage(int damage);
    void heal(int amount);
    void kill();
    
    double distanceTo(const NPC& other) const;
    void print() const;
};

class Druid : public NPC {
public:
    Druid(const std::string& name, int x, int y);
    std::string getType() const override;
    void accept(BattleVisitor& visitor, NPC& other) override;
    int getAttackPower() const override;
    int getDefense() const override;
    std::string getKillMessage(const std::string& victimType) const override;
};

class Robber : public NPC {
public:
    Robber(const std::string& name, int x, int y);
    std::string getType() const override;
    void accept(BattleVisitor& visitor, NPC& other) override;
    int getAttackPower() const override;
    int getDefense() const override;
    std::string getKillMessage(const std::string& victimType) const override;
};

class Werewolf : public NPC {
public:
    Werewolf(const std::string& name, int x, int y);
    std::string getType() const override;
    void accept(BattleVisitor& visitor, NPC& other) override;
    int getAttackPower() const override;
    int getDefense() const override;
    std::string getKillMessage(const std::string& victimType) const override;
};

#endif