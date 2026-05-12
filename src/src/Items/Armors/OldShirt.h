//
// Created by gerw on 8/20/24.
//

#ifndef QT_PROGRAMMING_2024_OLDSHIRT_H
#define QT_PROGRAMMING_2024_OLDSHIRT_H

#include "Armor.h"

class OldShirt: public Armor {
public:
    explicit OldShirt(QGraphicsItem *parent = nullptr);
    
    // 实现纯虚函数
    QString getName() const override;
    int calculateDamageReduction(int originalDamage, DamageType damageType) override;
    bool isValid() const override;
    QString getStatusInfo() const override;
    
protected:
    void loadArmorSprite() override;
};

#endif //QT_PROGRAMMING_2024_OLDSHIRT_H
