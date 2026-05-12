#ifndef SNIPERRIFLE_H
#define SNIPERRIFLE_H

#include "Weapon.h"
#include <QObject>

class SniperBullet;

class SniperRifle : public Weapon {
public:
    explicit SniperRifle(QGraphicsItem* parent = nullptr);
    
    // 武器名称
    QString getName() const override { return "狙击枪"; }
    
    // 武器使用
    bool canAttack() const override;
    void attack(Character* attacker, const QPointF& direction) override;
    
    // 弹药系统
    int getAmmo() const override { return m_ammo; }
    void consumeAmmo() override;
    void reload() { m_ammo = MAX_AMMO; }  // 重新装弹
    
    // 攻击间隔（毫秒）- 狙击枪射速很慢但伤害高
    int getAttackInterval() const override { return 2500; }
    
    // 伤害值 - 狙击枪伤害很高，大量伤害
    int getDamage() const override { return 75; }
    
    // 攻击范围 - 狙击枪范围最远
    float getRange() const override { return 800; }

protected:
    void loadWeaponSprite() override;
    
private:
    void performSniperAttack(Character* attacker, const QPointF& direction);
    
    int m_ammo;
    static const int MAX_AMMO = 5;  // 狙击枪弹夹很小，较少的子弹数
};

// 狙击枪子弹类 - 带移动动画版本
class SniperBullet : public QGraphicsRectItem {
public:
    SniperBullet(const QPointF& startPos, const QPointF& direction, float speed, int damage, QGraphicsItem* parent = nullptr);
    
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

#endif // SNIPERRIFLE_H
