#ifndef ITEMDROP_H
#define ITEMDROP_H

#include <QGraphicsPixmapItem>
#include <QTimer>
#include <QGraphicsTextItem>
#include <QObject>

// 前向声明
class Character;
class Weapon;

enum class DropType {
    WeaponKnife,      // 小刀武器
    WeaponBall,       // 实心球武器
    WeaponRifle,      // 步枪武器
    WeaponSniperRifle, // 狙击枪武器
    EquipmentBandage,  // 绷带
    EquipmentMedkit,   // 医疗箱
    EquipmentAdrenaline, // 肾上腺素
    ArmorHat,         // 帽子护甲
    ArmorHelmet       // 头盔护甲
};

class ItemDrop : public QGraphicsPixmapItem {
public:
    explicit ItemDrop(DropType type, QGraphicsItem* parent = nullptr);
    virtual ~ItemDrop() = default;
    
    // 获取掉落物品类型
    DropType getDropType() const { return m_dropType; }
    
    // 检查是否可以被拾取
    bool canBePickedUp() const;
    
    // 被拾取时的处理
    void onPickedUp(Character* character);
    
    // 设置掉落位置
    void setDropPosition(const QPointF& position);
    
    // 开始掉落动画
    void startDrop();
    
protected:
    void loadDropSprite();
    
private:
    DropType m_dropType;
    bool m_isPickable;
    QTimer* m_dropTimer;
    QGraphicsTextItem* m_nameTag;  // 显示物品名称
    
    QString getDropName() const;
    QPixmap getDropIcon() const;
    void createNameTag();
    
    // 掉落动画相关
    QPointF m_dropStartPos;
    QPointF m_dropEndPos;
    
    void updateDropAnimation();
};

#endif // ITEMDROP_H
