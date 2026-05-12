//
// Created by gerw on 8/20/24.
//

#include "Armor.h"
#include <QDebug>

// 老的Armor类实现（保持兼容性）
OldArmor::OldArmor(QGraphicsItem *parent, const QString &pixmapPath) : Item(parent, pixmapPath) {

}

void OldArmor::mountToParent() {
    Mountable::mountToParent();
    setScale(0.1); // Much smaller scale
    setPos(-20, -60); // Closer to character
    setVisible(false); // Hide armor icons for now
    if (pixmapItem != nullptr) {
        pixmapItem->setPos(0, 0);
    }
}

void OldArmor::unmount() {
    Mountable::unmount();
    setScale(0.8);
    if (pixmapItem != nullptr) {
        pixmapItem->setPos(0, -120);
    }
}

// 新的护甲系统实现
Armor::Armor(ArmorType type, QGraphicsItem* parent) 
    : Item(parent, ""), m_armorType(type) {
    // 不在构造函数中调用纯虚函数，由子类在构造函数中调用
    setZValue(50); // 确保护甲显示在角色上方
    qDebug() << "创建护甲，类型:" << static_cast<int>(type);
}
