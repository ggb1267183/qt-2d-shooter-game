#ifndef WEAPON_H
#define WEAPON_H

#include "../Item.h"
#include <QString>

enum class WeaponType {
    Fist,      // 拳头 - 近战武器
    Knife,     // 小刀 - 近战武器
    Ball,      // 实心球 - 投掷武器
    Rifle,     // 步枪 - 远程武器
    SniperRifle // 狙击枪 - 远程武器
};

class Character;

class Weapon : public Item {
public:
    explicit Weapon(WeaponType type, QGraphicsItem* parent = nullptr);
    virtual ~Weapon() = default;
    
    // 武器类型
    WeaponType getType() const { return m_weaponType; }
    
    // 武器名称
    virtual QString getName() const = 0;
    
    // 武器使用
    virtual bool canAttack() const = 0;
    virtual void attack(Character* attacker, const QPointF& direction) = 0;
    
    // 弹药/使用次数
    virtual int getAmmo() const { return -1; } // -1表示无限使用
    virtual void consumeAmmo() {} // 消耗弹药
    
    // 攻击间隔（毫秒）
    virtual int getAttackInterval() const = 0;
    
    // 伤害值
    virtual int getDamage() const = 0;
    
    // 攻击范围
    virtual float getRange() const = 0;
    
    // 重置攻击冷却时间
    void resetCooldown();
    
    // 检查是否在冷却中
    bool isOnCooldown() const;
    
    // 公开loadWeaponSprite方法，以便在设置武器时调用
    virtual void loadWeaponSprite() = 0;

protected:
    WeaponType m_weaponType;
    qint64 m_lastAttackTime;

private:
    void setupWeapon();
};

#endif // WEAPON_H
