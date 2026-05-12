#include "Platform.h"
#include <QDebug>

Platform::Platform(TerrainType terrainType, const QRectF& platformRect, QGraphicsItem* parent)
    : QGraphicsPixmapItem(parent)
    , m_terrainType(terrainType)
    , m_platformRect(platformRect)
{
    // 设置平台位置
    setPos(platformRect.topLeft());
    
    // 加载平台纹理
    loadPlatformTexture();
    
    // 设置z值，确保平台在角色下方但在地形上方
    setZValue(-0.5);
}

bool Platform::isCharacterOnPlatform(const QPointF& characterPos, const QRectF& characterBounds) const
{
    // 角色的脚部位置 (角色的底部)
    qreal characterFootY = characterPos.y();
    qreal characterCenterX = characterPos.x();
    qreal characterHalfWidth = 16; // 角色宽度的一半
    
    // 检查角色是否在平台的水平范围内
    bool inHorizontalRange = (characterCenterX + characterHalfWidth >= m_platformRect.left()) &&
                            (characterCenterX - characterHalfWidth <= m_platformRect.right());
    
    // 检查角色是否在平台上方且足够接近平台表面
    // 允许更大的垂直容错范围以便角色能够落在平台上
    bool nearPlatformSurface = (characterFootY >= m_platformRect.top() - 20) &&
                              (characterFootY <= m_platformRect.top() + 20);
    
    return inHorizontalRange && nearPlatformSurface;
}

float Platform::getSpeedMultiplier() const
{
    switch (m_terrainType) {
        case TerrainType::Ice:
            return 1.5f; // 冰面移动速度增加50%
        case TerrainType::Dirt:
        case TerrainType::Grass:
        default:
            return 1.0f; // 正常速度
    }
}

bool Platform::providesHiding() const
{
    return m_terrainType == TerrainType::Grass;
}

void Platform::loadPlatformTexture()
{
    QString texturePath;
    
    switch (m_terrainType) {
        case TerrainType::Dirt:
            texturePath = ":/Items/Platforms/platform_dirt.png";
            break;
        case TerrainType::Grass:
            texturePath = ":/Items/Platforms/platform_grass.png";
            break;
        case TerrainType::Ice:
            texturePath = ":/Items/Platforms/platform_ice.png";
            break;
    }
    
    QPixmap texture(texturePath);
    if (texture.isNull()) {
        qDebug() << "Warning: Could not load platform texture:" << texturePath;
        // 创建简单的颜色填充平台作为后备
        texture = QPixmap(static_cast<int>(m_platformRect.width()), static_cast<int>(m_platformRect.height()));
        
        QColor platformColor;
        switch (m_terrainType) {
            case TerrainType::Dirt:
                platformColor = QColor(101, 67, 33); // 深棕色
                break;
            case TerrainType::Grass:
                platformColor = QColor(0, 100, 0); // 深绿色
                break;
            case TerrainType::Ice:
                platformColor = QColor(135, 206, 250); // 天蓝色
                break;
        }
        texture.fill(platformColor);
    } else {
        // 缩放纹理到平台大小
        texture = texture.scaled(static_cast<int>(m_platformRect.width()), 
                                static_cast<int>(m_platformRect.height()), 
                                Qt::IgnoreAspectRatio, 
                                Qt::SmoothTransformation);
    }
    
    setPixmap(texture);
}
