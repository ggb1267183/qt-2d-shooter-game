//
// Created by gerw on 8/21/24.
//

#ifndef QT_PROGRAMMING_2024_FLAMEBREAKERARMOR_H
#define QT_PROGRAMMING_2024_FLAMEBREAKERARMOR_H

#include "Armor.h"

class FlamebreakerArmor : public Armor {
public:
    explicit FlamebreakerArmor(QGraphicsItem *parent = nullptr);
    
    // 实现纯虚函数
    QString getName() const override;
    int calculateDamageReduction(int originalDamage, DamageType damageType) override;
    bool isValid() const override;
    QString getStatusInfo() const override;
    
protected:
    void loadArmorSprite() override;
};

#endif //QT_PROGRAMMING_2024_FLAMEBREAKERARMOR_H
