//
// Created by gerw on 8/20/24.
//

#ifndef QT_PROGRAMMING_2024_BATTLESCENE_H
#define QT_PROGRAMMING_2024_BATTLESCENE_H

#include <QKeyEvent>
#include <QTimer>
#include "Scene.h"
#include "../Items/Maps/Map.h"
#include "../Items/Maps/Battlefield.h"
#include "../Items/Characters/Character.h"
#include "../Items/Armors/Armor.h"  // 添加护甲头文件以获取DamageType
#include "../UI/UIManager.h"

class DropManager;
class ItemDrop;

class BattleScene : public Scene {
Q_OBJECT

public:
    explicit BattleScene(QObject *parent);

    void processInput() override;
    void processMovement() override;
    void processPicking() override;

protected slots:
    void update() override;
    void updatePhysics(); // New physics update slot

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;

private:
    Mountable* findNearestUnmountedMountable(const QPointF& pos, qreal distance_threshold);
    ItemDrop* findNearestItemDrop(const QPointF& pos, qreal distance_threshold);
    Mountable* pickupMountable(Character* character, Mountable* mountable);
    
    // Terrain effect methods
    void processTerrainEffects();
    void applyTerrainEffectsToPlayer(Character* player);
    
    // Platform collision detection
    void handlePlatformCollision(Character* player);
    
    // Game state management
    void checkGameEnd();
    void showGameEndMessage(const QString& winner);
    void resetGame();  // 重置游戏状态

public:
    // Combat system - public so weapons can call it
    void handleMeleeAttack(Character* attacker, const QPointF& attackDirection, float range, int damage, DamageType damageType);

private:

    Map *map;
    Battlefield *battlefield;  // Reference to battlefield for terrain effects
    Character *player1;    // First player
    Character *player2;    // Second player (for dual-player support)
    Armor *spareArmor;
    UIManager *uiManager;  // UI management system
    DropManager *dropManager;  // Item drop system
    
    QTimer *physicsTimer;  // Timer for physics updates
    qint64 lastPhysicsTime; // For delta time calculation
    
    // Game state
    bool gameEnded = false;
    QString gameWinner;
};

#endif //QT_PROGRAMMING_2024_BATTLESCENE_H
