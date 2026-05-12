#ifndef DROPMANAGER_H
#define DROPMANAGER_H

#include <QObject>
#include <QTimer>
#include <QList>
#include <QRandomGenerator>

class BattleScene;
class ItemDrop;

class DropManager {
public:
    explicit DropManager(BattleScene* scene);
    
    // 开始掉落系统
    void startDropSystem();
    
    // 停止掉落系统
    void stopDropSystem();
    
    // 手动触发掉落
    void triggerRandomDrop();
    
private:
    void onDropTimer();
    
private:
    BattleScene* m_scene;
    QTimer* m_dropTimer;
    
    // 掉落配置
    static const int DROP_INTERVAL_MIN = 5000;   // 最小掉落间隔（毫秒）
    static const int DROP_INTERVAL_MAX = 10000;  // 最大掉落间隔（毫秒）
    
    // 掉落权重（数值越大越容易掉落）
    struct DropWeight {
        int weaponKnife = 15;
        int weaponBall = 15;
        int weaponRifle = 10;
        int weaponSniperRifle = 5;
        int equipmentBandage = 20;
        int equipmentMedkit = 10;
        int equipmentAdrenaline = 10;
        int armorHat = 8;      // 帽子护甲 (8%)
        int armorHelmet = 7;   // 头盔护甲 (7%)
    } dropWeights;
    
    // 辅助方法
    int getRandomDropType() const;
    QPointF getRandomDropPosition() const;
    void scheduleNextDrop();
};

#endif // DROPMANAGER_H
