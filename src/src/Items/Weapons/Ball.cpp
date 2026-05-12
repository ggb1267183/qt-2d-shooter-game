#include "Ball.h"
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

Ball::Ball(QGraphicsItem* parent) : Weapon(WeaponType::Ball, parent), m_ammo(MAX_AMMO) {
    loadWeaponSprite();
}

void Ball::loadWeaponSprite() {
    // 实心球的图标
    // TODO: 加载真实的实心球图标资源
    QPixmap ballIcon(32, 32);
    ballIcon.fill(Qt::transparent);
}

bool Ball::canAttack() const {
    return !isOnCooldown() && m_ammo > 0;
}

void Ball::consumeAmmo() {
    if (m_ammo > 0) {
        m_ammo--;
    }
}

void Ball::attack(Character* attacker, const QPointF& direction) {
    if (!canAttack() || attacker == nullptr) {
        return;
    }
    
    // 记录攻击时间
    m_lastAttackTime = QDateTime::currentMSecsSinceEpoch();
    
    // 消耗弹药
    consumeAmmo();
    
    // 执行投掷攻击
    performThrowAttack(attacker, direction);
    
    qDebug() << "实心球投掷! 伤害:" << getDamage() << "剩余弹药:" << m_ammo;
    
    // 弹药耗尽后延迟删除武器，避免在方法执行期间删除自身
    if (m_ammo == 0 && attacker) {
        qDebug() << "实心球弹药耗尽，准备移除武器";
        // 使用定时器延迟删除，避免在当前方法执行期间删除自身
        QTimer::singleShot(1, [attacker]() {
            attacker->setWeapon(new Fist(attacker));  // 重置为拳头武器
            qDebug() << "实心球已从角色手中移除，恢复拳头武器";
        });
    }
}

void Ball::performThrowAttack(Character* attacker, const QPointF& direction) {
    // 获取场景
    QGraphicsScene* scene = attacker->scene();
    if (scene == nullptr) {
        qDebug() << "Warning: Cannot throw ball - no scene";
        return;
    }
    
    // 创建投射物
    QPointF startPos = attacker->pos() + QPointF(0, -20); // 从角色稍上方发射
    float speed = 200.0f; // 像素/秒
    
    BallProjectile* projectile = new BallProjectile(startPos, direction, speed, getDamage(), attacker);
    scene->addItem(projectile);
    projectile->startMoving();  // 开始移动
}

// BallProjectile 类实现
BallProjectile::BallProjectile(const QPointF& startPos, const QPointF& direction, float speed, int damage, Character* attacker, QGraphicsItem* parent)
    : QGraphicsEllipseItem(-8, -8, 16, 16, parent)  // 16x16 像素的圆形
    , m_velocity(direction * speed)
    , m_damage(damage)
    , m_expired(false)
    , m_lifetime(3.0f)  // 3秒后自动消失
    , m_updateTimer(nullptr)
    , m_startTime(QDateTime::currentMSecsSinceEpoch())
    , m_attacker(attacker)
{
    // 设置位置
    setPos(startPos);
    
    // 设置外观 - 深红色实心球
    setPen(QPen(Qt::darkRed, 2));
    setBrush(QBrush(Qt::red));
    
    // 设置z值确保显示在前面
    setZValue(100);
}

void BallProjectile::startMoving() {
    // 创建更新计时器
    m_updateTimer = new QTimer();
    m_updateTimer->setInterval(16);  // 约60FPS
    QObject::connect(m_updateTimer, &QTimer::timeout, [this]() { this->update(); });
    m_updateTimer->start();
}

void BallProjectile::update() {
    if (m_expired) {
        return;
    }
    
    // 更新位置
    float deltaTime = 0.016f; // 约16ms
    QPointF newPos = pos() + m_velocity * deltaTime;
    setPos(newPos);
    
    // 简单的重力效果
    m_velocity.setY(m_velocity.y() + 150.0f * deltaTime);  // 重力加速度
    
    // 更新生存时间
    m_lifetime -= deltaTime;
    if (m_lifetime <= 0) {
        explode();
        return;
    }
    
    // 检查边界
    QGraphicsScene* scene = this->scene();
    if (scene) {
        QRectF sceneRect = scene->sceneRect();
        if (!sceneRect.contains(pos())) {
            explode();
            return;
        }
    }
    
    // 检查碰撞
    checkCollision();
}

void BallProjectile::checkCollision() {
    QGraphicsScene* scene = this->scene();
    if (!scene) return;
    
    // 获取碰撞的物品
    QList<QGraphicsItem*> collidingItems = this->collidingItems();
    
    for (QGraphicsItem* item : collidingItems) {
        // 检查是否撞到角色
        Character* character = dynamic_cast<Character*>(item);
        if (character && character != m_attacker) { // 避免与投掷者碰撞
            // 造成实心球伤害，使用新的带伤害类型的方法
            character->takeDamage(m_damage, DamageType::Ball);
            qDebug() << "实心球击中目标! 造成伤害:" << m_damage << "目标血量:" << character->getHealth();
            
            explode();
            return;
        }
    }
    
    // 如果collidingItems()没有检测到，尝试手动距离检测作为备用
    QList<QGraphicsItem*> items = scene->items();
    for (QGraphicsItem* item : items) {
        Character* character = dynamic_cast<Character*>(item);
        if (character && character != m_attacker) {
            // 计算距离
            QPointF ballPos = pos();
            QPointF characterPos = character->pos();
            QPointF distance = ballPos - characterPos;
            float dist = sqrt(distance.x() * distance.x() + distance.y() * distance.y());
            
            // 如果距离足够近，认为击中
            if (dist < 30.0f) {  // 30像素的碰撞检测范围（球比子弹大一些）
                character->takeDamage(m_damage, DamageType::Ball);
                qDebug() << "实心球击中目标（距离检测）! 造成伤害:" << m_damage << "距离:" << dist << "目标血量:" << character->getHealth();
                
                explode();
                return;
            }
        }
    }
}

void BallProjectile::explode() {
    // 创建爆炸特效
    if (scene()) {
        WeaponEffectsManager::instance().createBallEffects(pos(), scene());
    }
    
    m_expired = true;
    
    // 停止更新
    if (m_updateTimer) {
        m_updateTimer->stop();
        delete m_updateTimer;  // 直接删除
        m_updateTimer = nullptr;
    }
    
    // 从场景中移除
    if (scene()) {
        scene()->removeItem(this);
    }
    
    qDebug() << "实心球爆炸并产生特效!";
    
    // 对于QGraphicsItem派生类，使用直接删除但要小心定时器回调
    // 使用QTimer::singleShot来延迟删除，避免在定时器回调中直接删除
    QTimer::singleShot(0, [this]() {
        delete this;
    });
}
