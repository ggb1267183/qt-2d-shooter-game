#ifndef BALL_H
#define BALL_H

#include "Weapon.h"
#include <QGraphicsEllipseItem>
#include <QTimer>
#include <QObject>

// 前向声明
class BallProjectile;

class Ball : public Weapon {
public:
    explicit Ball(QGraphicsItem* parent = nullptr);
    
    // 武器名称
    QString getName() const override { return "实心球"; }
    
    // 武器使用
    bool canAttack() const override;
    void attack(Character* attacker, const QPointF& direction) override;
    
    // 弹药限制 - 实心球有限制数量
    int getAmmo() const override { return m_ammo; }
    void consumeAmmo() override;
    
    // 攻击间隔（毫秒）- 投掷需要时间
    int getAttackInterval() const override { return 1200; }
    
    // 伤害值 - 投掷武器伤害适中
    int getDamage() const override { return 30; }
    
    // 攻击范围 - 投掷距离较远
    float getRange() const override { return 300; }

protected:
    void loadWeaponSprite() override;
    
private:
    void performThrowAttack(Character* attacker, const QPointF& direction);
    
    int m_ammo;  // 弹药数量
    static const int MAX_AMMO = 5;  // 最大弹药数
};

// 实心球投射物类
class BallProjectile : public QGraphicsEllipseItem {
public:
    BallProjectile(const QPointF& startPos, const QPointF& direction, float speed, int damage, Character* attacker = nullptr, QGraphicsItem* parent = nullptr);
    
    void startMoving();  // 开始移动
    bool isExpired() const { return m_expired; }
    int getDamage() const { return m_damage; }
    
private:
    QPointF m_velocity;
    int m_damage;
    bool m_expired;
    float m_lifetime;  // 存在时间（秒）
    QTimer* m_updateTimer;
    qint64 m_startTime;  // 开始时间
    Character* m_attacker;  // 投掷者（避免自碰撞）
    
    void update();
    void checkCollision();
    void explode();
};

#endif // BALL_H
