#include "SniperRifle.h"
#include "Fist.h"
#include "../Characters/Character.h"
#include "../../Scenes/BattleScene.h"
#include "../Effects/WeaponEffects.h"
#include <QDateTime>
#include <QDebug>
#include <QGraphicsScene>
#include <QPen>
#include <QBrush>
#include <QTimer>
#include <QtMath>

SniperRifle::SniperRifle(QGraphicsItem* parent) : Weapon(WeaponType::SniperRifle, parent), m_ammo(MAX_AMMO) {
    loadWeaponSprite();
}

void SniperRifle::loadWeaponSprite() {
    QPixmap sniperRifleSprite(":/Items/Effects/Weapons/SniperRifle/sniper_rifle.png");
    if (sniperRifleSprite.isNull()) {
        sniperRifleSprite = QPixmap(40, 32);
        sniperRifleSprite.fill(Qt::transparent);
        QPainter painter(&sniperRifleSprite);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setPen(QPen(Qt::black, 2));
        painter.setBrush(QColor(40, 40, 40));
        painter.drawRect(4, 12, 32, 8);
        painter.setBrush(QColor(60, 60, 60));
        painter.drawEllipse(8, 10, 12, 12); // 瞄准镜
        qDebug() << "Warning: Could not load sniper rifle sprite, using placeholder";
    } else {
        sniperRifleSprite = sniperRifleSprite.scaled(40, 32, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        qDebug() << "Successfully loaded sniper rifle sprite";
    }
    
    if (pixmapItem) {
        pixmapItem->setPixmap(sniperRifleSprite);
    }
}

bool SniperRifle::canAttack() const {
    return !isOnCooldown() && m_ammo > 0;
}

void SniperRifle::consumeAmmo() {
    if (m_ammo > 0) {
        m_ammo--;
    }
}

void SniperRifle::attack(Character* attacker, const QPointF& direction) {
    if (!canAttack() || !attacker) return;
    
    resetCooldown();  // 修正方法名
    consumeAmmo();
    
    // 计算起始位置
    QPointF startPos = attacker->pos() + direction * 30;
    
    // 创建狙击子弹
    SniperBullet* bullet = new SniperBullet(startPos, direction, 800.0f, 80, nullptr);
    
    // 添加到场景
    QGraphicsScene* scene = attacker->scene();
    if (scene) {
        scene->addItem(bullet);
    }
    
    // 启动子弹移动
    bullet->startMovement(attacker);
    
    qDebug() << "狙击枪开火！剩余弹药:" << m_ammo;
    
    // 创建枪口火焰特效
    WeaponEffectsManager::instance().createMuzzleFlash(startPos, WeaponType::SniperRifle, scene);
    
    // 弹药耗尽后延迟删除武器，避免在方法执行期间删除自身
    if (m_ammo == 0 && attacker) {
        qDebug() << "狙击枪弹药耗尽，准备移除武器";
        // 使用定时器延迟删除，避免在当前方法执行期间删除自身
        QTimer::singleShot(1, [attacker]() {
            attacker->setWeapon(new Fist(attacker));  // 重置为拳头武器
            qDebug() << "狙击枪已从角色手中移除，恢复拳头武器";
        });
    }
}

// SniperBullet 类实现
SniperBullet::SniperBullet(const QPointF& startPos, const QPointF& direction, float speed, int damage, QGraphicsItem* parent)
    : QGraphicsRectItem(-6, -3, 12, 6, parent)
    , m_startPos(startPos)
    , m_speed(speed)
    , m_range(1000.0f)
    , m_distanceTraveled(0)
    , m_damage(damage)
{
    // 归一化方向向量
    float length = sqrt(direction.x() * direction.x() + direction.y() * direction.y());
    if (length > 0) {
        m_direction = QPointF(direction.x() / length, direction.y() / length);
    } else {
        m_direction = QPointF(1, 0);
    }
    
    setPos(startPos);
    setPen(QPen(Qt::red, 2));
    setBrush(QBrush(Qt::red));
    setZValue(1000);
    
    m_moveTimer = new QTimer();
    m_moveTimer->setInterval(16);
    
    qDebug() << "创建狙击子弹在位置:" << startPos << "方向:" << direction << "速度:" << speed;
}

void SniperBullet::startMovement(Character* shooter) {
    m_shooter = shooter;
    
    QObject::connect(m_moveTimer, &QTimer::timeout, [this]() {
        float deltaTime = 16.0f / 1000.0f;
        float moveDistance = m_speed * deltaTime;
        
        QPointF newPos = pos() + m_direction * moveDistance;
        setPos(newPos);
        
        m_distanceTraveled += moveDistance;
        
        if (m_distanceTraveled >= m_range || !scene() || !scene()->sceneRect().contains(newPos)) {
            deleteBullet();
            return;
        }
        
        checkHit(m_shooter);
    });
    
    m_moveTimer->start();
}

void SniperBullet::deleteBullet() {
    if (m_moveTimer) {
        m_moveTimer->stop();
        delete m_moveTimer;  // 直接删除定时器，避免deleteLater
        m_moveTimer = nullptr;
    }
    
    if (scene()) {
        scene()->removeItem(this);
    }
    
    // 对于QGraphicsItem派生类，使用QTimer::singleShot延迟删除以避免在定时器回调中的问题
    QTimer::singleShot(0, [this]() {
        delete this;
    });
}

void SniperBullet::checkHit(Character* shooter) {
    if (!scene() || !shooter) return;
    
    // 使用collidingItems()方法检查碰撞
    QList<QGraphicsItem*> collidingItems = this->collidingItems();
    
    for (QGraphicsItem* item : collidingItems) {
        Character* character = dynamic_cast<Character*>(item);
        if (character && character != shooter) {
            // 造成子弹伤害，使用新的带伤害类型的方法
            character->takeDamage(m_damage, DamageType::Bullet);
            qDebug() << "狙击子弹击中目标，造成" << m_damage << "点伤害，目标血量:" << character->getHealth();
            
            deleteBullet();
            return;
        }
    }
    
    // 如果collidingItems()没有检测到，尝试手动距离检测作为备用
    QList<QGraphicsItem*> items = scene()->items();
    for (QGraphicsItem* item : items) {
        Character* character = dynamic_cast<Character*>(item);
        if (character && character != shooter) {
            // 计算距离
            QPointF bulletPos = pos();
            QPointF characterPos = character->pos();
            QPointF distance = bulletPos - characterPos;
            float dist = sqrt(distance.x() * distance.x() + distance.y() * distance.y());
            
            // 如果距离足够近，认为击中
            if (dist < 25.0f) {  // 25像素的碰撞检测范围
                character->takeDamage(m_damage, DamageType::Bullet);
                qDebug() << "狙击子弹击中目标（距离检测），造成" << m_damage << "点伤害，距离:" << dist << "目标血量:" << character->getHealth();
                
                deleteBullet();
                return;
            }
        }
    }
}
