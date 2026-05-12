#ifndef RIFLE_H
#define RIFLE_H

#include "Weapon.h"
#include <QObject>

class Bullet;

class Rifle : public Weapon {
public:
    explicit Rifle(QGraphicsItem* parent = nullptr);
    
    // 武器名称
    QString getName() const override { return "步枪"; }
    
    // 武器使用
    bool canAttack() const override;
    void attack(Character* attacker, const QPointF& direction) override;
    
    // 弹药系统
    int getAmmo() const override { return m_ammo; }
    void consumeAmmo() override;
    void reload() { m_ammo = MAX_AMMO; }  // 重新装弹
    
    // 攻击间隔（毫秒）- 自动武器射速较快 (4%)
    int getAttackInterval() const override { return 250; }
    
    // 伤害值 - 子弹伤害中等
    int getDamage() const override { return 20; }
    
    // 攻击范围 - 远程武器范围很远
    float getRange() const override { return 500; }

protected:
    void loadWeaponSprite() override;
    
private:
    void performRangedAttack(Character* attacker, const QPointF& direction);
    
    int m_ammo;
    static const int MAX_AMMO = 15;  // 弹夹容量 - 较少的子弹数
};

// 子弹类 - 带移动动画版本
class Bullet : public QGraphicsRectItem {
public:
    Bullet(const QPointF& startPos, const QPointF& direction, float speed, int damage, QGraphicsItem* parent = nullptr);
    
    void startMovement(Character* shooter);  // 开始移动动画和命中检测
    int getDamage() const { return m_damage; }
    
private:
    QPointF m_direction;
    QPointF m_startPos;
    float m_speed;
    float m_range;
    float m_distanceTraveled;
    int m_damage;
    Character* m_shooter;
    QTimer* m_moveTimer;
    
    void checkHit(Character* shooter);
    void deleteBullet();
};

#endif // RIFLE_H
