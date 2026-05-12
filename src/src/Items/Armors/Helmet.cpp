#include "Helmet.h"
#include <QDebug>
#include <QPixmap>
#include <QPainter>
#include <QtMath>

Helmet::Helmet(QGraphicsItem* parent) : Armor(ArmorType::Helmet, parent), m_durability(MAX_DURABILITY) {
    qDebug() << "创建头盔护甲，耐久度:" << m_durability;
    loadArmorSprite();
}

void Helmet::loadArmorSprite() {
    QPixmap helmetSprite(":/Items/Armors/helmet.png");
    if (helmetSprite.isNull()) {
        // 创建默认的头盔图标
        helmetSprite = QPixmap(32, 32);
        helmetSprite.fill(Qt::transparent);
        QPainter painter(&helmetSprite);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setPen(QPen(Qt::darkGray, 2));
        painter.setBrush(QColor(150, 150, 150));
        painter.drawEllipse(4, 4, 24, 20); // 头盔主体
        painter.setBrush(QColor(80, 80, 80));
        painter.drawRect(8, 12, 16, 4);    // 护目镜
        qDebug() << "警告：无法加载头盔图片，使用默认图标";
    } else {
        // 调整大小以适合角色
        helmetSprite = helmetSprite.scaled(32, 32, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        qDebug() << "成功加载头盔图片";
    }
    
    // 创建或设置图片到pixmapItem
    if (!pixmapItem) {
        pixmapItem = new QGraphicsPixmapItem(helmetSprite, this);
    } else {
        pixmapItem->setPixmap(helmetSprite);
    }
}

int Helmet::calculateDamageReduction(int originalDamage, DamageType damageType) {
    if (!isValid()) {
        // 头盔已损坏，不提供防护
        return originalDamage;
    }
    
    switch (damageType) {
        case DamageType::Bullet: {
            // 头盔吸收70%的子弹伤害
            int absorbedDamage = originalDamage * 0.7;
            int playerDamage = originalDamage - absorbedDamage;
            
            // 头盔受到伤害
            takeDamage(absorbedDamage, damageType);
            
            qDebug() << "头盔吸收" << absorbedDamage << "点子弹伤害，玩家受到" << playerDamage << "点伤害";
            return playerDamage;
        }
        
        case DamageType::Fist:
        case DamageType::Knife:
        case DamageType::Ball:
            // 对其他武器不提供防护
            return originalDamage;
    }
    return originalDamage;
}

void Helmet::takeDamage(int damage, DamageType damageType) {
    if (damageType == DamageType::Bullet) {
        m_durability = qMax(0, m_durability - damage);
        qDebug() << "头盔受到" << damage << "点伤害，剩余耐久度:" << m_durability;
        
        if (m_durability <= 0) {
            qDebug() << "头盔已损坏！";
        }
    }
}

QString Helmet::getStatusInfo() const {
    if (!isValid()) {
        return "头盔 - 已损坏";
    }
    
    return QString("头盔 - 耐久度: %1/%2").arg(m_durability).arg(MAX_DURABILITY);
}
