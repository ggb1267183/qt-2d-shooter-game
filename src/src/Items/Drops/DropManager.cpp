#include "DropManager.h"
#include "ItemDrop.h"
#include "../../Scenes/BattleScene.h"
#include <QDebug>
#include <QGraphicsScene>

DropManager::DropManager(BattleScene* scene)
    : m_scene(scene)
    , m_dropTimer(new QTimer())
{
    QObject::connect(m_dropTimer, &QTimer::timeout, [this]() {
        onDropTimer();
    });
}

void DropManager::startDropSystem() {
    qDebug() << "启动物品掉落系统";
    scheduleNextDrop();
}

void DropManager::stopDropSystem() {
    qDebug() << "停止物品掉落系统";
    m_dropTimer->stop();
}

void DropManager::scheduleNextDrop() {
    // 随机设置下次掉落时间
    int interval = QRandomGenerator::global()->bounded(DROP_INTERVAL_MIN, DROP_INTERVAL_MAX + 1);
    m_dropTimer->start(interval);
    qDebug() << "下次物品掉落将在" << (interval / 1000.0) << "秒后";
}

void DropManager::onDropTimer() {
    triggerRandomDrop();
    scheduleNextDrop();  // 安排下次掉落
}

void DropManager::triggerRandomDrop() {
    if (!m_scene) {
        qDebug() << "错误：场景为空，无法掉落物品";
        return;
    }
    
    // 随机选择掉落类型
    int dropTypeIndex = getRandomDropType();
    DropType dropType = static_cast<DropType>(dropTypeIndex);
    
    // 随机选择掉落位置
    QPointF dropPosition = getRandomDropPosition();
    
    // 创建掉落物品
    ItemDrop* drop = new ItemDrop(dropType);
    drop->setDropPosition(dropPosition);
    
    // 添加到场景
    m_scene->addItem(drop);
    drop->startDrop();
    
    qDebug() << "掉落物品类型:" << static_cast<int>(dropType) << "at position:" << dropPosition;
}

int DropManager::getRandomDropType() const {
    // 计算总权重
    int totalWeight = dropWeights.weaponKnife + dropWeights.weaponBall + 
                      dropWeights.weaponRifle + dropWeights.weaponSniperRifle +
                      dropWeights.equipmentBandage + dropWeights.equipmentMedkit + 
                      dropWeights.equipmentAdrenaline + dropWeights.armorHat + 
                      dropWeights.armorHelmet;
    
    // 随机选择
    int randomValue = QRandomGenerator::global()->bounded(totalWeight);
    int currentWeight = 0;
    
    currentWeight += dropWeights.weaponKnife;
    if (randomValue < currentWeight) return static_cast<int>(DropType::WeaponKnife);
    
    currentWeight += dropWeights.weaponBall;
    if (randomValue < currentWeight) return static_cast<int>(DropType::WeaponBall);
    
    currentWeight += dropWeights.weaponRifle;
    if (randomValue < currentWeight) return static_cast<int>(DropType::WeaponRifle);
    
    currentWeight += dropWeights.weaponSniperRifle;
    if (randomValue < currentWeight) return static_cast<int>(DropType::WeaponSniperRifle);
    
    currentWeight += dropWeights.equipmentBandage;
    if (randomValue < currentWeight) return static_cast<int>(DropType::EquipmentBandage);
    
    currentWeight += dropWeights.equipmentMedkit;
    if (randomValue < currentWeight) return static_cast<int>(DropType::EquipmentMedkit);
    
    currentWeight += dropWeights.equipmentAdrenaline;
    if (randomValue < currentWeight) return static_cast<int>(DropType::EquipmentAdrenaline);
    
    currentWeight += dropWeights.armorHat;
    if (randomValue < currentWeight) return static_cast<int>(DropType::ArmorHat);
    
    return static_cast<int>(DropType::ArmorHelmet);
}

QPointF DropManager::getRandomDropPosition() const {
    if (!m_scene) {
        return QPointF(0, 0);
    }
    
    // 定义平台位置（与Battlefield.cpp中的设置完全一致）
    QRectF sceneRect = m_scene->sceneRect();
    qreal sceneWidth = sceneRect.width();
    qreal groundLevel = 720 * 0.63; // 使用与Battlefield相同的ground level计算公式
    
    // 定义7个平台的准确位置（使用与Battlefield相同的坐标）
    QList<QRectF> platformDropAreas;
    
    // 平台1: 左侧低平台 - 草地材质 (高度: groundLevel - 80)
    platformDropAreas.append(QRectF(sceneWidth * 0.05, groundLevel - 80, 120, 20));
    
    // 平台2: 左中平台 - 土地材质 (高度: groundLevel - 140)
    platformDropAreas.append(QRectF(sceneWidth * 0.20, groundLevel - 140, 100, 20));
    
    // 平台3: 中央平台 - 冰面材质 (高度: groundLevel - 200)
    platformDropAreas.append(QRectF(sceneWidth * 0.35, groundLevel - 200, 120, 20));
    
    // 平台4: 右中平台 - 草地材质 (高度: groundLevel - 160)
    platformDropAreas.append(QRectF(sceneWidth * 0.55, groundLevel - 160, 100, 20));
    
    // 平台5: 右侧平台 - 土地材质 (高度: groundLevel - 100)
    platformDropAreas.append(QRectF(sceneWidth * 0.70, groundLevel - 100, 110, 20));
    
    // 平台6: 右上高平台 - 冰面材质 (高度: groundLevel - 180)
    platformDropAreas.append(QRectF(sceneWidth * 0.75, groundLevel - 180, 120, 20));
    
    // 平台7: 左上最高平台 - 草地材质 (高度: groundLevel - 220)
    platformDropAreas.append(QRectF(sceneWidth * 0.15, groundLevel - 220, 110, 20));
    
    // 添加地面区域作为掉落选择
    platformDropAreas.append(QRectF(0, groundLevel, sceneWidth, 20)); // 地面
    
    // 随机选择一个平台
    int platformIndex = QRandomGenerator::global()->bounded(platformDropAreas.size());
    QRectF selectedPlatform = platformDropAreas[platformIndex];
    
    // 在选中的平台区域内随机选择位置
    qreal x = selectedPlatform.left() + QRandomGenerator::global()->bounded(static_cast<int>(selectedPlatform.width()));
    qreal y = selectedPlatform.top(); // 直接在平台表面位置
    
    qDebug() << "选择掉落位置 - 平台索引:" << platformIndex << "位置:" << QPointF(x, y) << "groundLevel:" << groundLevel;
    
    return QPointF(x, y);
}
