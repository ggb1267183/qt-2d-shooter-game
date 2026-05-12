#ifndef PLATFORM_H
#define PLATFORM_H

#include <QGraphicsPixmapItem>
#include <QRectF>
#include "Terrain.h"

// 平台类
class Platform : public QGraphicsPixmapItem {
public:
    explicit Platform(TerrainType terrainType, const QRectF& platformRect, QGraphicsItem* parent = nullptr);
    
    // 获取平台矩形区域
    QRectF getPlatformRect() const { return m_platformRect; }
    
    // 获取平台高度（顶部y坐标）
    qreal getHeight() const { return m_platformRect.top(); }
    
    // 获取地形类型
    TerrainType getTerrainType() const { return m_terrainType; }
    
    // 检查角色是否在平台上
    bool isCharacterOnPlatform(const QPointF& characterPos, const QRectF& characterBounds) const;
    
    // 获取地形特效
    float getSpeedMultiplier() const;
    bool providesHiding() const;

private:
    TerrainType m_terrainType;
    QRectF m_platformRect;
    
    void loadPlatformTexture();
};

#endif // PLATFORM_H
