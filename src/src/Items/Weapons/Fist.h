#ifndef FIST_H
#define FIST_H

#include "Weapon.h"

class Fist : public Weapon {
public:
    explicit Fist(QGraphicsItem* parent = nullptr);
    
    // 武器接口实现
    QString getName() const override { return "拳头"; }
    bool canAttack() const override { return !isOnCooldown(); }
    void attack(Character* attacker, const QPointF& direction) override;
    int getAttackInterval() const override { return 800; } // 800毫秒攻击间隔
    int getDamage() const override { return 15; } // 15点伤害
    float getRange() const override { return 50.0f; } // 50像素攻击范围

protected:
    void loadWeaponSprite() override;

private:
    void performMeleeAttack(Character* attacker, const QPointF& direction);
};

#endif // FIST_H
