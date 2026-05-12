#ifndef MEDICALITEM_H
#define MEDICALITEM_H

#include "../Item.h"
#include <QTimer>
#include <QGraphicsPixmapItem>

// 医疗道具类型枚举
enum class MedicalItemType {
    Bandage,        // 绷带 - 恢复少量血量
    MedicalKit,     // 医疗箱 - 恢复全部血量
    Adrenaline      // 肾上腺素 - 加速+持续回血
};

// 医疗道具基类
class MedicalItem : public Item {
public:
    explicit MedicalItem(MedicalItemType type, QGraphicsItem* parent = nullptr);
    virtual ~MedicalItem() = default;

    // 获取道具类型
    MedicalItemType getType() const { return m_type; }
    
    // 使用道具效果（由角色调用）
    virtual void applyEffect(class Character* character) = 0;
    
    // 获取道具名称
    virtual QString getName() const = 0;
    
    // 获取道具描述
    virtual QString getDescription() const = 0;

protected:
    void loadSprite(const QString& spritePath);
    
private:
    MedicalItemType m_type;
};

// 绷带类 - 恢复少量血量
class Bandage : public MedicalItem {
public:
    explicit Bandage(QGraphicsItem* parent = nullptr);
    
    void applyEffect(Character* character) override;
    QString getName() const override { return "绷带"; }
    QString getDescription() const override { return "恢复25点生命值"; }
    
private:
    static const int HEAL_AMOUNT = 25;
};

// 医疗箱类 - 恢复全部血量
class MedicalKit : public MedicalItem {
public:
    explicit MedicalKit(QGraphicsItem* parent = nullptr);
    
    void applyEffect(Character* character) override;
    QString getName() const override { return "医疗箱"; }
    QString getDescription() const override { return "完全恢复生命值"; }
};

// 肾上腺素类 - 加速+持续回血
class Adrenaline : public MedicalItem {
public:
    explicit Adrenaline(QGraphicsItem* parent = nullptr);
    
    void applyEffect(Character* character) override;
    QString getName() const override { return "肾上腺素"; }
    QString getDescription() const override { return "15秒加速移动并持续回血"; }
    
private:
    static constexpr int DURATION_MS = 15000;  // 15秒持续时间
    static constexpr float SPEED_MULTIPLIER = 1.5f;  // 1.5倍移动速度
    static constexpr int HEAL_PER_SECOND = 3;  // 每秒回血3点
};

#endif // MEDICALITEM_H
