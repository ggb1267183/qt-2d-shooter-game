#include "Weapon.h"
#include <QDateTime>
#include <QDebug>

Weapon::Weapon(WeaponType type, QGraphicsItem* parent) 
    : Item(parent, "")
    , m_weaponType(type)
    , m_lastAttackTime(0)
{
    // 创建pixmapItem如果不存在
    if (!pixmapItem) {
        pixmapItem = new QGraphicsPixmapItem(this);
    }
    setupWeapon();
    // 不在构造函数中调用纯虚函数
}

void Weapon::resetCooldown() {
    m_lastAttackTime = 0;
}

bool Weapon::isOnCooldown() const {
    qint64 currentTime = QDateTime::currentMSecsSinceEpoch();
    return (currentTime - m_lastAttackTime) < getAttackInterval();
}

void Weapon::setupWeapon() {
    // 设置武器的基本属性
    setZValue(1); // 确保武器显示在角色上方
}
