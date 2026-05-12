//
// Created by gerw on 8/20/24.
//

#include "OldShirt.h"

OldShirt::OldShirt(QGraphicsItem *parent) : Armor(ArmorType::Hat, parent) {
    loadArmorSprite();
}

QString OldShirt::getName() const {
    return "旧衬衫";
}

int OldShirt::calculateDamageReduction(int originalDamage, DamageType damageType) {
    // 旧衬衫提供基础保护，所有伤害减少10%
    return static_cast<int>(originalDamage * 0.9);
}

bool OldShirt::isValid() const {
    return true; // 旧衬衫永远有效
}

QString OldShirt::getStatusInfo() const {
    return "基础护甲 - 减少10%伤害";
}

void OldShirt::loadArmorSprite() {
    // 加载旧衬衫图标
    if (pixmapItem) {
        pixmapItem->setPixmap(QPixmap(":/Items/Armors/OldShirt/BotW_Old_Shirt_Icon.png"));
    }
}
