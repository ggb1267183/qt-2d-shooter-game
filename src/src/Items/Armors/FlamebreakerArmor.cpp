//
// Created by gerw on 8/21/24.
//

#include "FlamebreakerArmor.h"

FlamebreakerArmor::FlamebreakerArmor(QGraphicsItem *parent) : Armor(ArmorType::Hat, parent) {
    loadArmorSprite();
}

QString FlamebreakerArmor::getName() const {
    return "炎焰防护服";
}

int FlamebreakerArmor::calculateDamageReduction(int originalDamage, DamageType damageType) {
    // 炎焰防护服提供中等保护，所有伤害减少30%
    int reducedDamage = static_cast<int>(originalDamage * 0.7);
    qDebug() << "炎焰防护服减少伤害从" << originalDamage << "到" << reducedDamage;
    return reducedDamage;
}

bool FlamebreakerArmor::isValid() const {
    return true; // 炎焰防护服永远有效
}

QString FlamebreakerArmor::getStatusInfo() const {
    return "炎焰防护服 - 减少30%伤害";
}

void FlamebreakerArmor::loadArmorSprite() {
    // 加载炎焰防护服图标
    if (pixmapItem) {
        pixmapItem->setPixmap(QPixmap(":/Items/Armors/FlamebreakerArmor/BotW_Flamebreaker_Armor_Icon.png"));
    }
}
