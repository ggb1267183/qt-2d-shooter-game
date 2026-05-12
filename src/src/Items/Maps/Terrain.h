#ifndef TERRAIN_H
#define TERRAIN_H

#include <QGraphicsPixmapItem>
#include <QRectF>

// 地形类型枚举
enum class TerrainType {
    Dirt,   // 土地 - 无特效
    Grass,  // 草地 - 蹲下隐身
    Ice     // 冰场 - 移动速度增加
};

// 地形区域类
class TerrainArea : public QGraphicsPixmapItem {
public:
    explicit TerrainArea(TerrainType type, const QRectF& area, QGraphicsItem* parent = nullptr);
    
    // 获取地形类型
    TerrainType getType() const { return m_type; }
    
    // 获取地形区域
    QRectF getArea() const { return m_area; }
    
    // 检查点是否在地形内
    bool containsPoint(const QPointF& point) const;
    
    // 获取地形特效
    float getSpeedMultiplier() const;
    bool providesHiding() const;
    
private:
    TerrainType m_type;
    QRectF m_area;
    
    void loadTerrainTexture();
};

#endif // TERRAIN_H
