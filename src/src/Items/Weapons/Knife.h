#ifndef KNIFE_H
#define KNIFE_H

#include "Weapon.h"

class Knife : public Weapon {
public:
    explicit Knife(QGraphicsItem* parent = nullptr);
    
    // 武器名称
    QString getName() const override { return "小刀"; }
    
    // 武器使用
    bool canAttack() const override;
    void attack(Character* attacker, const QPointF& direction) override;
    
    // 攻击间隔（毫秒）- 比拳头更快
    int getAttackInterval() const override { return 600; }
    
    // 伤害值 - 比拳头更高
    int getDamage() const override { return 25; }
    
    // 攻击范围 - 稍微远一点
    float getRange() const override { return 60; }

protected:
    void loadWeaponSprite() override;
    
private:
    void performMeleeAttack(Character* attacker, const QPointF& direction);
};

#endif // KNIFE_H
