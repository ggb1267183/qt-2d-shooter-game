#include "Hat.h"
#include <QDebug>
#include <QPixmap>
#include <QPainter>

Hat::Hat(QGraphicsItem* parent) : Armor(ArmorType::Hat, parent) {
    qDebug() << "创建帽子护甲";
    loadArmorSprite();
}

void Hat::loadArmorSprite() {
    QPixmap hatSprite(":/Items/Armors/hat.png");
    if (hatSprite.isNull()) {
        // 创建默认的帽子图标
        hatSprite = QPixmap(32, 32);
        hatSprite.fill(Qt::transparent);
        QPainter painter(&hatSprite);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setPen(QPen(Qt::darkBlue, 2));
        painter.setBrush(QColor(100, 100, 200));
        painter.drawEllipse(4, 8, 24, 16); // 帽子主体
        painter.drawRect(2, 20, 28, 4);    // 帽檐
        qDebug() << "警告：无法加载帽子图片，使用默认图标";
    } else {
        // 调整大小以适合角色
        hatSprite = hatSprite.scaled(32, 32, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        qDebug() << "成功加载帽子图片";
    }
    
    // 创建或设置图片到pixmapItem
    if (!pixmapItem) {
        pixmapItem = new QGraphicsPixmapItem(hatSprite, this);
    } else {
        pixmapItem->setPixmap(hatSprite);
    }
}

int Hat::calculateDamageReduction(int originalDamage, DamageType damageType) {
    switch (damageType) {
        case DamageType::Fist:
            // 帽子完全免疫拳头伤害
            qDebug() << "帽子免疫拳头伤害" << originalDamage << "点";
            return 0;
            
        case DamageType::Knife: {
            // 小刀伤害减半
            int reducedDamage = originalDamage / 2;
            qDebug() << "帽子减少小刀伤害从" << originalDamage << "到" << reducedDamage;
            return reducedDamage;
        }
            
        case DamageType::Bullet:
        case DamageType::Ball:
            // 对其他武器不提供防护
            return originalDamage;
            
        default:
            return originalDamage;
    }
}
