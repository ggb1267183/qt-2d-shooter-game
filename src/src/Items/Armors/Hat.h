#ifndef HAT_H
#define HAT_H

#include "Armor.h"

class Hat : public Armor {
public:
    explicit Hat(QGraphicsItem* parent = nullptr);
    
    // 护甲接口实现
    QString getName() const override { return "帽子"; }
    
    // 伤害减免：免疫拳头伤害，小刀伤害减半
    int calculateDamageReduction(int originalDamage, DamageType damageType) override;
    
    // 帽子不会损坏，永远有效
    bool isValid() const override { return true; }
    
    // 帽子状态信息
    QString getStatusInfo() const override { return "帽子 - 免疫拳头伤害"; }

protected:
    void loadArmorSprite() override;
};

#endif // HAT_H
