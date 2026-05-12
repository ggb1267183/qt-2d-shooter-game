#ifndef HELMET_H
#define HELMET_H

#include "Armor.h"

class Helmet : public Armor {
public:
    explicit Helmet(QGraphicsItem* parent = nullptr);
    
    // 护甲接口实现
    QString getName() const override { return "头盔"; }
    
    // 伤害减免：吸收子弹伤害的70%
    int calculateDamageReduction(int originalDamage, DamageType damageType) override;
    
    // 检查头盔耐久度
    bool isValid() const override { return m_durability > 0; }
    
    // 头盔受到伤害，减少耐久度
    void takeDamage(int damage, DamageType damageType) override;
    
    // 头盔状态信息
    QString getStatusInfo() const override;
    
    // 获取耐久度
    int getDurability() const { return m_durability; }
    int getMaxDurability() const { return MAX_DURABILITY; }

protected:
    void loadArmorSprite() override;

private:
    int m_durability;
    static const int MAX_DURABILITY = 100; // 头盔最大耐久度
};

#endif // HELMET_H
