#include "Knife.h"
#include "../Characters/Character.h"
#include "../../Scenes/BattleScene.h"
#include "../Effects/WeaponEffects.h"
#include <QDateTime>
#include <QDebug>
#include <QGraphicsScene>
#include <QPainter>

Knife::Knife(QGraphicsItem* parent) : Weapon(WeaponType::Knife, parent) {
    loadWeaponSprite();
}

void Knife::loadWeaponSprite() {
    // 加载小刀图片资源
    QPixmap knifeSprite(":/Items/Effects/Weapons/Knife/knife.png");
    
    if (knifeSprite.isNull()) {
        // 如果加载失败，创建一个简单的代替图形
        knifeSprite = QPixmap(32, 32);
        knifeSprite.fill(Qt::transparent);
        
        QPainter painter(&knifeSprite);
        painter.setRenderHint(QPainter::Antialiasing);
        
        // 绘制一个简单的小刀形状
        painter.setPen(QPen(QColor(150, 150, 150), 2));
        painter.setBrush(QColor(200, 200, 200));
        
        // 刀刃部分
        QPolygonF blade;
        blade << QPointF(16, 5) << QPointF(20, 15) << QPointF(16, 25) << QPointF(12, 15);
        painter.drawPolygon(blade);
        
        // 刀柄部分
        painter.setBrush(QColor(139, 69, 19)); // 棕色刀柄
        painter.drawRect(14, 25, 4, 6);
        
        qDebug() << "Warning: Could not load knife sprite, using placeholder";
    } else {
        // 缩放到合适的手持武器大小
        knifeSprite = knifeSprite.scaled(24, 24, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        qDebug() << "Successfully loaded knife sprite";
    }
    
    if (pixmapItem) {
        pixmapItem->setPixmap(knifeSprite);
    }
}

bool Knife::canAttack() const {
    return !isOnCooldown();
}

void Knife::attack(Character* attacker, const QPointF& direction) {
    if (!canAttack() || attacker == nullptr) {
        return;
    }
    
    // 记录攻击时间
    m_lastAttackTime = QDateTime::currentMSecsSinceEpoch();
    
    // 执行近战攻击
    performMeleeAttack(attacker, direction);
    
    qDebug() << "小刀攻击! 伤害:" << getDamage();
}

void Knife::performMeleeAttack(Character* attacker, const QPointF& direction) {
    // 获取场景，尝试转换为BattleScene
    QGraphicsScene* scene = attacker->scene();
    BattleScene* battleScene = dynamic_cast<BattleScene*>(scene);
    
    if (battleScene != nullptr) {
        // 创建小刀攻击特效
        WeaponEffectsManager::instance().createKnifeEffects(attacker, direction, scene);
        
        // 通过BattleScene处理攻击，传递小刀伤害类型
        battleScene->handleMeleeAttack(attacker, direction, getRange(), getDamage(), DamageType::Knife);
    } else {
        qDebug() << "Warning: Cannot handle knife attack - scene is not BattleScene";
    }
}
