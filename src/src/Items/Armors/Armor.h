//
// Created by gerw on 8/20/24.
//

#ifndef QT_PROGRAMMING_2024_ARMOR_H
#define QT_PROGRAMMING_2024_ARMOR_H

#include "../Item.h"
#include "../Mountable.h"
#include <QString>

// 老的Armor类保持兼容性
class OldArmor : public Item, public Mountable {
public:
    explicit OldArmor(QGraphicsItem *parent, const QString &pixmapPath);
    void mountToParent() override;
    void unmount() override;
};

// 新的护甲系统
enum class ArmorType {
    Hat,      // 帽子 - 免疫拳头伤害，降低小刀伤害
    Helmet    // 头盔 - 吸收子弹伤害，有耐久度
};

enum class DamageType {
    Fist,
    Knife, 
    Bullet,    // 包括步枪和狙击枪
    Ball       // 实心球
};

class Character;

class Armor : public Item {
public:
    explicit Armor(ArmorType type, QGraphicsItem* parent = nullptr);
    virtual ~Armor() = default;
    
    // 护甲类型
    ArmorType getType() const { return m_armorType; }
    
    // 护甲名称
    virtual QString getName() const = 0;
    
    // 伤害减免计算 - 返回玩家实际受到的伤害
    virtual int calculateDamageReduction(int originalDamage, DamageType damageType) = 0;
    
    // 检查护甲是否还有效
    virtual bool isValid() const = 0;
    
    // 护甲受到伤害（仅对有耐久度的护甲有效）
    virtual void takeDamage(int damage, DamageType damageType) {}
    
    // 获取护甲状态信息（用于UI显示）
    virtual QString getStatusInfo() const = 0;

protected:
    virtual void loadArmorSprite() = 0;
    
    ArmorType m_armorType;
};

#endif //QT_PROGRAMMING_2024_ARMOR_H
