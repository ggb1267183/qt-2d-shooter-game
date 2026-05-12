#include "Terrain.h"
#include <QDebug>

TerrainArea::TerrainArea(TerrainType type, const QRectF& area, QGraphicsItem* parent)
    : QGraphicsPixmapItem(parent)
    , m_type(type)
    , m_area(area)
{
    // 设置位置和大小
    setPos(area.topLeft());
    
    // 加载对应的地形纹理
    loadTerrainTexture();
    
    // 设置z值，确保地形在角色下方
    setZValue(-1);
}

bool TerrainArea::containsPoint(const QPointF& point) const
{
    return m_area.contains(point);
}

float TerrainArea::getSpeedMultiplier() const
{
    switch (m_type) {
        case TerrainType::Ice:
            return 1.5f; // 冰场移动速度增加50%
        case TerrainType::Dirt:
        case TerrainType::Grass:
        default:
            return 1.0f; // 正常速度
    }
}

bool TerrainArea::providesHiding() const
{
    return m_type == TerrainType::Grass;
}

void TerrainArea::loadTerrainTexture()
{
    QString texturePath;
    
    switch (m_type) {
        case TerrainType::Dirt:
            texturePath = ":/Items/Terrains/dirt.png";
            break;
        case TerrainType::Grass:
            texturePath = ":/Items/Terrains/grass.png";
            break;
        case TerrainType::Ice:
            texturePath = ":/Items/Terrains/ice.png";
            break;
    }
    
    QPixmap texture(texturePath);
    if (texture.isNull()) {
        qDebug() << "Warning: Could not load terrain texture:" << texturePath;
        // 创建一个简单的颜色填充作为后备
        texture = QPixmap(static_cast<int>(m_area.width()), static_cast<int>(m_area.height()));
        switch (m_type) {
            case TerrainType::Dirt:
                texture.fill(QColor(139, 69, 19)); // 棕色
                break;
            case TerrainType::Grass:
                texture.fill(QColor(34, 139, 34)); // 绿色
                break;
            case TerrainType::Ice:
                texture.fill(QColor(173, 216, 230)); // 浅蓝色
                break;
        }
    } else {
        // 如果有纹理，缩放到合适大小
        texture = texture.scaled(static_cast<int>(m_area.width()), 
                                static_cast<int>(m_area.height()), 
                                Qt::IgnoreAspectRatio, 
                                Qt::SmoothTransformation);
    }
    
    setPixmap(texture);
}
