//
// Created by gerw on 8/21/24.
//

#include "Battlefield.h"
#include <QPainter>
#include <QLinearGradient>

Battlefield::Battlefield(QGraphicsItem *parent) : Map(parent, "") 
{
    // 不使用背景图像，改为自定义绘制
    // 设置平台和地形
    setupPlatforms();
    setupTerrainAreas();
}

qreal Battlefield::getFloorHeight() const {
    // 返回固定的地面高度
    return 720 * 0.63; // 大约在屏幕的63%高度处
}

QRectF Battlefield::boundingRect() const
{
    // 返回固定的地图尺寸，确保能正确绘制
    return QRectF(0, 0, 1280, 720);
}

TerrainType Battlefield::getTerrainTypeAtPosition(const QPointF& position) const
{
    // 首先检查是否在平台上
    for (Platform* platform : m_platforms) {
        if (platform->isCharacterOnPlatform(position, QRectF(-16, -32, 32, 32))) {
            return platform->getTerrainType();
        }
    }
    
    // 然后检查地面地形
    for (TerrainArea* terrain : m_terrainAreas) {
        if (terrain->containsPoint(position)) {
            return terrain->getType();
        }
    }
    
    // 默认返回土地
    return TerrainType::Dirt;
}

float Battlefield::getSpeedMultiplierAtPosition(const QPointF& position) const
{
    TerrainType terrainType = getTerrainTypeAtPosition(position);
    switch (terrainType) {
        case TerrainType::Ice:
            return 1.5f; // 冰面速度增加50%
        case TerrainType::Dirt:
        case TerrainType::Grass:
        default:
            return 1.0f; // 正常速度
    }
}

bool Battlefield::hasHidingAtPosition(const QPointF& position, bool isCrouching) const
{
    if (!isCrouching) {
        return false; // 只有蹲下才能隐身
    }
    
    TerrainType terrainType = getTerrainTypeAtPosition(position);
    return terrainType == TerrainType::Grass;
}

qreal Battlefield::getGroundHeightAtPosition(const QPointF& position) const
{
    // 检查是否在平台上
    for (Platform* platform : m_platforms) {
        if (platform->isCharacterOnPlatform(position, QRectF(-16, -32, 32, 32))) {
            return platform->getHeight();
        }
    }
    
    // 返回默认地面高度
    return getFloorHeight();
}

void Battlefield::setupPlatforms()
{
    // 使用固定的场景尺寸
    QRectF sceneRect(0, 0, 1280, 720);
    qreal groundLevel = getFloorHeight();
    qreal sceneWidth = sceneRect.width();
    
    // 清空现有平台
    qDeleteAll(m_platforms);
    m_platforms.clear();
    
    // 重新设计平台布局，避免重叠，实现不同高度要求 (5%)
    
    // 平台1: 左侧低平台 - 草地材质 (高度: groundLevel - 80)
    Platform* grassPlatform1 = new Platform(TerrainType::Grass, 
                                           QRectF(sceneWidth * 0.05, groundLevel - 80, 120, 20), 
                                           this);
    m_platforms.append(grassPlatform1);
    
    // 平台2: 左中平台 - 土地材质 (高度: groundLevel - 140)
    Platform* dirtPlatform1 = new Platform(TerrainType::Dirt, 
                                          QRectF(sceneWidth * 0.20, groundLevel - 140, 100, 20), 
                                          this);
    m_platforms.append(dirtPlatform1);
    
    // 平台3: 中央平台 - 冰面材质 (高度: groundLevel - 200)
    Platform* icePlatform1 = new Platform(TerrainType::Ice, 
                                         QRectF(sceneWidth * 0.35, groundLevel - 200, 120, 20), 
                                         this);
    m_platforms.append(icePlatform1);
    
    // 平台4: 右中平台 - 草地材质 (高度: groundLevel - 160)
    Platform* grassPlatform2 = new Platform(TerrainType::Grass, 
                                           QRectF(sceneWidth * 0.55, groundLevel - 160, 100, 20), 
                                           this);
    m_platforms.append(grassPlatform2);
    
    // 平台5: 右侧平台 - 土地材质 (高度: groundLevel - 100)
    Platform* dirtPlatform2 = new Platform(TerrainType::Dirt, 
                                          QRectF(sceneWidth * 0.70, groundLevel - 100, 110, 20), 
                                          this);
    m_platforms.append(dirtPlatform2);
    
    // 平台6: 右上高平台 - 冰面材质 (降低高度，更容易跳上去)
    Platform* icePlatform2 = new Platform(TerrainType::Ice, 
                                         QRectF(sceneWidth * 0.75, groundLevel - 180, 120, 20), 
                                         this);
    m_platforms.append(icePlatform2);
    
    // 平台7: 左上最高平台 - 草地材质 (降低高度，调整位置)
    Platform* grassPlatform3 = new Platform(TerrainType::Grass, 
                                           QRectF(sceneWidth * 0.15, groundLevel - 220, 110, 20), 
                                           this);
    m_platforms.append(grassPlatform3);
}

void Battlefield::setupTerrainAreas()
{
    // 使用固定的场景尺寸
    QRectF sceneRect(0, 0, 1280, 720);
    qreal groundLevel = getFloorHeight();
    qreal sceneWidth = sceneRect.width();
    
    // 清空现有地形
    qDeleteAll(m_terrainAreas);
    m_terrainAreas.clear();
    
    // 创建地面地形区域 - 实现不同材质要求
    
    // 左侧草地区域 (4%) - 支持蹲下隐身
    TerrainArea* grassArea1 = new TerrainArea(TerrainType::Grass,
                                             QRectF(0, groundLevel, sceneWidth * 0.25, 80),
                                             this);
    m_terrainAreas.append(grassArea1);
    
    // 左中土地区域 (2%) - 无特效
    TerrainArea* dirtArea1 = new TerrainArea(TerrainType::Dirt,
                                            QRectF(sceneWidth * 0.25, groundLevel, sceneWidth * 0.2, 80),
                                            this);
    m_terrainAreas.append(dirtArea1);
    
    // 中央冰面区域 (4%) - 移动加速
    TerrainArea* iceArea1 = new TerrainArea(TerrainType::Ice,
                                           QRectF(sceneWidth * 0.45, groundLevel, sceneWidth * 0.25, 80),
                                           this);
    m_terrainAreas.append(iceArea1);
    
    // 右中草地区域 
    TerrainArea* grassArea2 = new TerrainArea(TerrainType::Grass,
                                             QRectF(sceneWidth * 0.7, groundLevel, sceneWidth * 0.15, 80),
                                             this);
    m_terrainAreas.append(grassArea2);
    
    // 右侧土地区域
    TerrainArea* dirtArea2 = new TerrainArea(TerrainType::Dirt,
                                            QRectF(sceneWidth * 0.85, groundLevel, sceneWidth * 0.15, 80),
                                            this);
    m_terrainAreas.append(dirtArea2);
}

void Battlefield::paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget)
{
    Q_UNUSED(option);
    Q_UNUSED(widget);
    
    // 使用固定的场景尺寸
    QRectF sceneRect(0, 0, 1280, 720);
    
    // 加载地形纹理
    static QPixmap dirtTexture(":/Items/Terrains/dirt.png");
    static QPixmap grassTexture(":/Items/Terrains/grass.png");
    static QPixmap iceTexture(":/Items/Terrains/ice.png");
    static QPixmap platformDirtTexture(":/Items/Platforms/platform_dirt.png");
    static QPixmap platformGrassTexture(":/Items/Platforms/platform_grass.png");
    static QPixmap platformIceTexture(":/Items/Platforms/platform_ice.png");
    
    // 创建背景渐变 (天空效果)
    QLinearGradient backgroundGradient(0, 0, 0, sceneRect.height());
    backgroundGradient.setColorAt(0, QColor(135, 206, 235)); // 天蓝色
    backgroundGradient.setColorAt(0.7, QColor(176, 224, 230)); // 粉蓝色
    backgroundGradient.setColorAt(1, QColor(240, 248, 255)); // 浅蓝色
    painter->fillRect(sceneRect, backgroundGradient);
    
    // 绘制地面地形区域
    for (TerrainArea* terrain : m_terrainAreas) {
        QRectF terrainRect = terrain->getArea();
        QPixmap textureToUse;
        QColor fallbackColor;
        
        switch (terrain->getType()) {
            case TerrainType::Dirt:
                textureToUse = dirtTexture;
                fallbackColor = QColor(139, 69, 19); // 棕色
                break;
            case TerrainType::Grass:
                textureToUse = grassTexture;
                fallbackColor = QColor(34, 139, 34); // 绿色
                break;
            case TerrainType::Ice:
                textureToUse = iceTexture;
                fallbackColor = QColor(173, 216, 230); // 浅蓝色
                break;
        }
        
        if (!textureToUse.isNull()) {
            // 平铺绘制纹理
            painter->drawTiledPixmap(terrainRect, textureToUse);
        } else {
            // 使用颜色填充作为备用
            painter->fillRect(terrainRect, fallbackColor);
        }
        
        // 绘制地形边框
        painter->setPen(QPen(fallbackColor.darker(150), 2));
        painter->drawRect(terrainRect);
    }
    
    // 绘制平台
    for (Platform* platform : m_platforms) {
        QRectF platformRect = platform->getPlatformRect();
        QPixmap textureToUse;
        QColor fallbackColor;
        
        switch (platform->getTerrainType()) {
            case TerrainType::Dirt:
                textureToUse = platformDirtTexture;
                fallbackColor = QColor(139, 69, 19);
                break;
            case TerrainType::Grass:
                textureToUse = platformGrassTexture;
                fallbackColor = QColor(34, 139, 34);
                break;
            case TerrainType::Ice:
                textureToUse = platformIceTexture;
                fallbackColor = QColor(173, 216, 230);
                break;
        }
        
        if (!textureToUse.isNull()) {
            painter->drawTiledPixmap(platformRect, textureToUse);
        } else {
            // 绘制立体平台效果
            painter->fillRect(platformRect, fallbackColor);
            
            // 添加立体效果
            painter->setPen(QPen(fallbackColor.lighter(150), 2));
            painter->drawLine(platformRect.topLeft(), platformRect.topRight());
            painter->drawLine(platformRect.topLeft(), platformRect.bottomLeft());
            
            painter->setPen(QPen(fallbackColor.darker(150), 2));
            painter->drawLine(platformRect.topRight(), platformRect.bottomRight());
            painter->drawLine(platformRect.bottomLeft(), platformRect.bottomRight());
        }
    }
    
    // 绘制地形标识（可选）
    painter->setFont(QFont("Arial", 10, QFont::Bold));
    
    // 为草地区域添加隐身提示
    for (TerrainArea* terrain : m_terrainAreas) {
        if (terrain->getType() == TerrainType::Grass) {
            QRectF rect = terrain->getArea();
            painter->setPen(QColor(255, 255, 255, 180));
            painter->drawText(rect.center() + QPointF(-30, 5), "草地: 蹲下隐身");
        }
    }
    
    // 为冰场区域添加加速提示
    for (TerrainArea* terrain : m_terrainAreas) {
        if (terrain->getType() == TerrainType::Ice) {
            QRectF rect = terrain->getArea();
            painter->setPen(QColor(255, 255, 255, 180));
            painter->drawText(rect.center() + QPointF(-30, 5), "冰场: 速度+50%");
        }
    }
}
