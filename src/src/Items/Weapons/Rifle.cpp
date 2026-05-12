#include "Rifle.h"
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

Rifle::Rifle(QGraphicsItem* parent) : Weapon(WeaponType::Rifle, parent), m_ammo(MAX_AMMO) {
    loadWeaponSprite();
}

void Rifle::loadWeaponSprite() {
    QPixmap rifleSprite(":/Items/Effects/Weapons/Rifle/rifle.png");
    if (rifleSprite.isNull()) {
        rifleSprite = QPixmap(32, 32);
        rifleSprite.fill(Qt::transparent);
        QPainter painter(&rifleSprite);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.setPen(QPen(Qt::darkGray, 2));
        painter.setBrush(QColor(120, 120, 120));
        painter.drawRect(8, 12, 16, 8);
        painter.setBrush(QColor(80, 80, 80));
        painter.drawRect(20, 16, 8, 4);
        qDebug() << "Warning: Could not load rifle sprite, using placeholder";
    } else {
        // 缩放到合适的手持武器大小
        rifleSprite = rifleSprite.scaled(32, 24, Qt::KeepAspectRatio, Qt::SmoothTransformation);
        qDebug() << "Successfully loaded rifle sprite";
    }
    
    if (pixmapItem) {
        pixmapItem->setPixmap(rifleSprite);
    }
}

bool Rifle::canAttack() const {
    return !isOnCooldown() && m_ammo > 0;
}

void Rifle::consumeAmmo() {
    if (m_ammo > 0) {
        m_ammo--;
    }
}

void Rifle::attack(Character* attacker, const QPointF& direction) {
    if (!canAttack() || attacker == nullptr) {
        return;
    }
    
    // 记录攻击时间
    m_lastAttackTime = QDateTime::currentMSecsSinceEpoch();
    
    // 消耗弹药
    consumeAmmo();
    
    // 执行远程攻击
    performRangedAttack(attacker, direction);
    
    qDebug() << "步枪射击! 伤害:" << getDamage() << "剩余弹药:" << m_ammo;
    
    // 弹药耗尽后延迟删除武器，避免在方法执行期间删除自身
    if (m_ammo == 0 && attacker) {
        qDebug() << "步枪弹药耗尽，准备移除武器";
        // 使用定时器延迟删除，避免在当前方法执行期间删除自身
        QTimer::singleShot(1, [attacker]() {
            attacker->setWeapon(new Fist(attacker));  // 重置为拳头武器
            qDebug() << "步枪已从角色手中移除，恢复拳头武器";
        });
    }
}

void Rifle::performRangedAttack(Character* attacker, const QPointF& direction) {
    // 获取场景
    QGraphicsScene* scene = attacker->scene();
    if (scene == nullptr) {
        qDebug() << "Warning: Cannot fire rifle - no scene";
        return;
    }
    
    // 创建步枪攻击特效
    WeaponEffectsManager::instance().createRifleEffects(attacker, direction, scene);
    
    // 创建子弹 - 显示飞行轨迹
    QPointF startPos = attacker->pos() + direction * 30; // 从角色前方发射
    float speed = 400.0f; // 像素/秒，子弹速度适中以便观察
    
    Bullet* bullet = new Bullet(startPos, direction, speed, getDamage());
    scene->addItem(bullet);
    bullet->startMovement(attacker);  // 开始移动动画和命中检测
}

// Bullet 类实现 - 带移动动画版本
Bullet::Bullet(const QPointF& startPos, const QPointF& direction, float speed, int damage, QGraphicsItem* parent)
    : QGraphicsRectItem(-4, -2, 8, 4, parent)  // 8x4 像素的矩形
    , m_startPos(startPos)
    , m_speed(speed)
    , m_range(800.0f)  // 固定射程
    , m_distanceTraveled(0)
    , m_damage(damage)
{
    // 归一化方向向量
    float length = sqrt(direction.x() * direction.x() + direction.y() * direction.y());
    if (length > 0) {
        m_direction = QPointF(direction.x() / length, direction.y() / length);
    } else {
        m_direction = QPointF(1, 0); // 默认向右
    }
    
    // 设置位置
    setPos(startPos);
    
    // 子弹外观 - 使用简单的黄色矩形
    setPen(QPen(Qt::yellow, 1));
    setBrush(QBrush(Qt::yellow));
    
    // 设置z值确保显示在前面
    setZValue(1000);
    
    // 创建移动定时器
    m_moveTimer = new QTimer();
    m_moveTimer->setInterval(16); // 60 FPS
    
    qDebug() << "创建子弹在位置:" << startPos << "方向:" << direction << "速度:" << speed;
}

void Bullet::startMovement(Character* shooter) {
    m_shooter = shooter;
    
    QObject::connect(m_moveTimer, &QTimer::timeout, [this]() {
        // 计算移动距离
        float deltaTime = 16.0f / 1000.0f; // 16ms 转换为秒
        float moveDistance = m_speed * deltaTime;
        
        // 更新位置
        QPointF newPos = pos() + m_direction * moveDistance;
        setPos(newPos);
        
        // 更新已移动距离
        m_distanceTraveled += moveDistance;
        
        // 检查是否超出射程或离开场景
        if (m_distanceTraveled >= m_range || !scene() || !scene()->sceneRect().contains(newPos)) {
            // 子弹消失
            deleteBullet();
            return;
        }
        
        // 检查碰撞
        checkHit(m_shooter);
    });
    
    m_moveTimer->start();
}

void Bullet::deleteBullet() {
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

void Bullet::checkHit(Character* shooter) {
    if (!scene() || !shooter) return;
    
    // 使用collidingItems()方法检查碰撞
    QList<QGraphicsItem*> collidingItems = this->collidingItems();
    
    for (QGraphicsItem* item : collidingItems) {
        Character* character = dynamic_cast<Character*>(item);
        if (character && character != shooter) {
            // 造成子弹伤害，使用新的带伤害类型的方法
            character->takeDamage(m_damage, DamageType::Bullet);
            qDebug() << "子弹击中目标，造成" << m_damage << "点伤害，目标血量:" << character->getHealth();
            
            // 删除子弹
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
                qDebug() << "子弹击中目标（距离检测），造成" << m_damage << "点伤害，距离:" << dist << "目标血量:" << character->getHealth();
                
                deleteBullet();
                return;
            }
        }
    }
}
