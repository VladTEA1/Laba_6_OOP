#ifndef BATTLEVISITOR_H
#define BATTLEVISITOR_H

#include "NPC.h"

class BattleVisitor {
public:
    virtual ~BattleVisitor() = default;
    
    virtual void visit(Druid& attacker, NPC& defender) = 0;
    virtual void visit(Robber& attacker, NPC& defender) = 0;
    virtual void visit(Werewolf& attacker, NPC& defender) = 0;
    
    virtual void setBattleRange(double range) = 0;
    virtual double getBattleRange() const = 0;
};

class CombatVisitor : public BattleVisitor {
private:
    double battleRange;
    
public:
    CombatVisitor(double range = 50.0);
    
    void visit(Druid& attacker, NPC& defender) override;
    void visit(Robber& attacker, NPC& defender) override;
    void visit(Werewolf& attacker, NPC& defender) override;
    
    void setBattleRange(double range) override { battleRange = range; }
    double getBattleRange() const override { return battleRange; }
    
private:
    bool canAttack(const NPC& attacker, const NPC& defender) const;
};

#endif