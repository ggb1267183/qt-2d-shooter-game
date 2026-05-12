#include "Fist.h"
#include "../Characters/Character.h"
#include "../../Scenes/BattleScene.h"
#include "../Effects/WeaponEffects.h"
#include <QDateTime>
#include <QDebug>
#include <QtMath>
#include <QGraphicsScene>

Fist::Fist(QGraphicsItem* parent) : Weapon(WeaponType::Fist, parent) {
    loadWeaponSprite();  // 在子类构造函数中调用
}

void Fist::loadWeaponSprite() {
    // 拳头不需要显示图标，因为是默认武器
    // 可以设置一个透明的小图标或者不显示
    QPixmap fistIcon(32, 32);
    fistIcon.fill(Qt::transparent);
    // Weapon类继承自Item，不直接支持setPixmap
    // 可以考虑用其他方式处理武器的显示
}

void Fist::attack(Character* attacker, const QPointF& direction) {
    if (!canAttack() || attacker == nullptr) {
        return;
    }
    
    // 记录攻击时间
    m_lastAttackTime = QDateTime::currentMSecsSinceEpoch();
    
    // 执行近战攻击
    performMeleeAttack(attacker, direction);
    
    qDebug() << "Fist attack! Damage:" << getDamage();
}

void Fist::performMeleeAttack(Character* attacker, const QPointF& direction) {
    // 获取场景，尝试转换为BattleScene
    QGraphicsScene* scene = attacker->scene();
    BattleScene* battleScene = dynamic_cast<BattleScene*>(scene);
    
    if (battleScene != nullptr) {
        // 创建拳头攻击特效
        WeaponEffectsManager::instance().createFistEffects(attacker, direction, scene);
        
        // 通过BattleScene处理攻击，传递拳头伤害类型
        battleScene->handleMeleeAttack(attacker, direction, getRange(), getDamage(), DamageType::Fist);
    } else {
        qDebug() << "Warning: Cannot handle melee attack - scene is not BattleScene";
    }
}
