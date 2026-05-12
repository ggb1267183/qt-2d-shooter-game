//
// Created by gerw on 8/21/24.
//

#ifndef QT_PROGRAMMING_2024_BATTLEFIELD_H
#define QT_PROGRAMMING_2024_BATTLEFIELD_H


#include "Map.h"
#include "Platform.h"
#include "Terrain.h"
#include <QList>

class Battlefield: public Map {
public:
    explicit Battlefield(QGraphicsItem *parent= nullptr);

    qreal getFloorHeight() const override;
    
    // 重写paint方法以绘制自定义地形
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
    
    // 重写boundingRect以提供正确的地图尺寸
    QRectF boundingRect() const override;
    
    // 新的地形系统方法
    QList<Platform*> getPlatforms() const { return m_platforms; }
    QList<TerrainArea*> getTerrainAreas() const { return m_terrainAreas; }
    
    // 获取角色当前所在的地形类型和特效
    TerrainType getTerrainTypeAtPosition(const QPointF& position) const;
    float getSpeedMultiplierAtPosition(const QPointF& position) const;
    bool hasHidingAtPosition(const QPointF& position, bool isCrouching) const;
    
    // 获取角色应该站立的地面高度（考虑平台）
    qreal getGroundHeightAtPosition(const QPointF& position) const;

private:
    QList<Platform*> m_platforms;
    QList<TerrainArea*> m_terrainAreas;
    
    void setupPlatforms();
    void setupTerrainAreas();
};


#endif //QT_PROGRAMMING_2024_BATTLEFIELD_H
