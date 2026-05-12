#include "MedicalItem.h"
#include "../Characters/Character.h"
#include <QDebug>
#include <QTimer>

MedicalItem::MedicalItem(MedicalItemType type, QGraphicsItem* parent) 
    : Item(parent, ""), m_type(type) {
    setZValue(100); // 确保医疗道具显示在合适的层级
}

void MedicalItem::loadSprite(const QString& spritePath) {
    if (pixmapItem) {
        delete pixmapItem;
        pixmapItem = nullptr;
    }
    
    QPixmap sprite(spritePath);
    if (sprite.isNull()) {
        qDebug() << "无法加载医疗道具图片:" << spritePath;
        // 创建默认图片
        sprite = QPixmap(32, 32);
        sprite.fill(Qt::green);
    }
    
    pixmapItem = new QGraphicsPixmapItem(sprite.scaled(32, 32, Qt::KeepAspectRatio, Qt::SmoothTransformation), this);
    pixmapItem->setOffset(-16, -16); // 居中显示
}

// 绷带实现
Bandage::Bandage(QGraphicsItem* parent) : MedicalItem(MedicalItemType::Bandage, parent) {
    loadSprite(":/Items/Effects/bandage.png");
}

void Bandage::applyEffect(Character* character) {
    if (!character) return;
    
    int currentHealth = character->getHealth();
    int maxHealth = character->getMaxHealth();
    int newHealth = qMin(maxHealth, currentHealth + HEAL_AMOUNT);
    
    character->setHealth(newHealth);
    qDebug() << character->getName() << "使用绷带，恢复" << (newHealth - currentHealth) << "点生命值";
}

// 医疗箱实现
MedicalKit::MedicalKit(QGraphicsItem* parent) : MedicalItem(MedicalItemType::MedicalKit, parent) {
    loadSprite(":/Items/Effects/medical_kit.png");
}

void MedicalKit::applyEffect(Character* character) {
    if (!character) return;
    
    int maxHealth = character->getMaxHealth();
    int healAmount = maxHealth - character->getHealth();
    
    character->setHealth(maxHealth);
    qDebug() << character->getName() << "使用医疗箱，完全恢复生命值，恢复了" << healAmount << "点";
}

// 肾上腺素实现
Adrenaline::Adrenaline(QGraphicsItem* parent) : MedicalItem(MedicalItemType::Adrenaline, parent) {
    loadSprite(":/Items/Effects/adrenaline.png");
}

void Adrenaline::applyEffect(Character* character) {
    if (!character) return;
    
    qDebug() << character->getName() << "使用肾上腺素，获得加速效果和持续回血";
    
    // 应用速度加成效果
    character->applySpeedBoost(SPEED_MULTIPLIER, DURATION_MS);
    
    // 创建持续回血效果
    QTimer* healTimer = new QTimer();
    healTimer->setInterval(1000); // 每秒触发一次
    
    // 记录剩余时间
    int remainingTime = DURATION_MS / 1000; // 转换为秒
    
    QObject::connect(healTimer, &QTimer::timeout, [character, healTimer, &remainingTime]() {
        if (remainingTime <= 0 || !character) {
            healTimer->deleteLater();
            return;
        }
        
        // 每秒回血
        int currentHealth = character->getHealth();
        int maxHealth = character->getMaxHealth();
        if (currentHealth < maxHealth) {
            int healAmount = qMin(HEAL_PER_SECOND, maxHealth - currentHealth);
            character->setHealth(currentHealth + healAmount);
            qDebug() << character->getName() << "肾上腺素回血" << healAmount << "点";
        }
        
        remainingTime--;
        if (remainingTime <= 0) {
            healTimer->deleteLater();
            qDebug() << character->getName() << "肾上腺素效果结束";
        }
    });
    
    healTimer->start();
}
