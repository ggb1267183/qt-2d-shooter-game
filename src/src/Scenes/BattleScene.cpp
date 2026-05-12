//
// Created by gerw on 8/20/24.
//

#include <QDebug>
#include <QElapsedTimer>
#include <QDateTime>
#include "BattleScene.h"
#include "../Items/Characters/Link.h"
#include "../Items/Maps/Battlefield.h"
#include "../Items/Armors/FlamebreakerArmor.h"
#include "../Items/Armors/Armor.h"  // 添加护甲头文件
#include "../Items/Drops/DropManager.h"
#include "../Items/Drops/ItemDrop.h"
#include "../Items/Weapons/Fist.h"
#include "../Items/Effects/WeaponEffects.h"

BattleScene::BattleScene(QObject *parent) : Scene(parent) {
    // This is useful if you want the scene to have the exact same dimensions as the view
    setSceneRect(0, 0, 1280, 720);
    map = new Battlefield();
    battlefield = dynamic_cast<Battlefield*>(map);  // Set battlefield reference for terrain effects
    
    // Create two players for dual-player support
    player1 = new Link(nullptr, 1);  // Player 1 (blue)
    player2 = new Link(nullptr, 2);  // Player 2 (red)
    
    // Create UI Manager
    uiManager = new UIManager();
    uiManager->setPlayer1(player1);
    uiManager->setPlayer2(player2);
    
    spareArmor = new FlamebreakerArmor();
    addItem(map);
    addItem(player1);
    addItem(player2);
    addItem(spareArmor);
    addItem(uiManager);  // Add UI to scene
    map->scaleToFitScene(this);
    
    // Position players at different spawn points
    QPointF spawnPos = map->getSpawnPos();
    player1->setPos(spawnPos.x() - 100, spawnPos.y());  // Player 1 to the left
    player2->setPos(spawnPos.x() + 100, spawnPos.y());  // Player 2 to the right
    
    // 设置备用护甲的位置（新的Armor系统不需要unmount）
    spareArmor->setPos(sceneRect().left() + (sceneRect().right() - sceneRect().left()) * 0.75, map->getFloorHeight());
    spareArmor->setVisible(false);  // 隐藏护甲图片，使其不显示
    
    // Setup physics timer
    physicsTimer = new QTimer(this);
    connect(physicsTimer, &QTimer::timeout, this, &BattleScene::updatePhysics);
    physicsTimer->start(16); // ~60 FPS physics updates
    lastPhysicsTime = QDateTime::currentMSecsSinceEpoch();
    
    // Setup drop manager
    dropManager = new DropManager(this);
    dropManager->startDropSystem();
}

void BattleScene::processInput() {
    Scene::processInput();
    if (player1 != nullptr) {
        player1->processInput();
    }
    if (player2 != nullptr) {
        player2->processInput();
    }
}

void BattleScene::keyPressEvent(QKeyEvent *event) {
    switch (event->key()) {
        // Player 1 controls (WASD + FG)
        case Qt::Key_A:
            if (player1 != nullptr) {
                player1->setLeftDown(true);
            }
            break;
        case Qt::Key_D:
            if (player1 != nullptr) {
                player1->setRightDown(true);
            }
            break;
        case Qt::Key_W:
            if (player1 != nullptr) {
                player1->setJumpDown(true);
            }
            break;
        case Qt::Key_S:
            if (player1 != nullptr) {
                player1->setCrouchDown(true);
                player1->setPickDown(true);  // S键同时触发蹲下和拾取
            }
            break;
        case Qt::Key_F:
            if (player1 != nullptr) {
                player1->setFireDown(true);
            }
            break;
            
        // Player 2 controls (Arrow keys + HL)
        case Qt::Key_Left:
            if (player2 != nullptr) {
                player2->setLeftDown(true);
            }
            break;
        case Qt::Key_Right:
            if (player2 != nullptr) {
                player2->setRightDown(true);
            }
            break;
        case Qt::Key_Up:
            if (player2 != nullptr) {
                player2->setJumpDown(true);
            }
            break;
        case Qt::Key_Down:
            if (player2 != nullptr) {
                player2->setCrouchDown(true);
                player2->setPickDown(true);  // ↓键同时触发蹲下和拾取
            }
            break;
        case Qt::Key_H:
            if (player2 != nullptr) {
                player2->setFireDown(true);
            }
            break;
        case Qt::Key_F1:
            // Toggle controls hint display
            if (uiManager != nullptr) {
                static bool showHint = false;  // 初始状态与UIManager保持一致（不显示）
                showHint = !showHint;
                uiManager->showControlsHint(showHint);
            }
            break;
            
        case Qt::Key_Escape:
            // 重新开始游戏
            if (gameEnded) {
                resetGame();
            }
            break;
            
        default:
            Scene::keyPressEvent(event);
    }
}

void BattleScene::keyReleaseEvent(QKeyEvent *event) {
    switch (event->key()) {
        // Player 1 controls release
        case Qt::Key_A:
            if (player1 != nullptr) {
                player1->setLeftDown(false);
            }
            break;
        case Qt::Key_D:
            if (player1 != nullptr) {
                player1->setRightDown(false);
            }
            break;
        case Qt::Key_W:
            if (player1 != nullptr) {
                player1->setJumpDown(false);
            }
            break;
        case Qt::Key_S:
            if (player1 != nullptr) {
                player1->setCrouchDown(false);
                player1->setPickDown(false);  // S键释放时同时取消蹲下和拾取
            }
            break;
        case Qt::Key_F:
            if (player1 != nullptr) {
                player1->setFireDown(false);
            }
            break;
            
        // Player 2 controls release
        case Qt::Key_Left:
            if (player2 != nullptr) {
                player2->setLeftDown(false);
            }
            break;
        case Qt::Key_Right:
            if (player2 != nullptr) {
                player2->setRightDown(false);
            }
            break;
        case Qt::Key_Up:
            if (player2 != nullptr) {
                player2->setJumpDown(false);
            }
            break;
        case Qt::Key_Down:
            if (player2 != nullptr) {
                player2->setCrouchDown(false);
                player2->setPickDown(false);  // ↓键释放时同时取消蹲下和拾取
            }
            break;
        case Qt::Key_H:
            if (player2 != nullptr) {
                player2->setFireDown(false);
            }
            break;
            
        default:
            Scene::keyReleaseEvent(event);
    }
}

void BattleScene::update() {
    Scene::update();
}

void BattleScene::updatePhysics() {
    // Calculate delta time
    qint64 currentTime = QDateTime::currentMSecsSinceEpoch();
    double deltaTime = (currentTime - lastPhysicsTime) / 1000.0; // Convert to seconds
    lastPhysicsTime = currentTime;
    
    // Process terrain effects before physics update
    processTerrainEffects();
    
    // Check for game end condition
    if (!gameEnded) {
        checkGameEnd();
    }
    
    // Update physics for both players
    if (player1 != nullptr && player1->getHealth() > 0) {
        player1->updatePhysics(deltaTime);
        handlePlatformCollision(player1);
        player1->handleCollisions();
    }
    if (player2 != nullptr && player2->getHealth() > 0) {
        player2->updatePhysics(deltaTime);
        handlePlatformCollision(player2);
        player2->handleCollisions();
    }
    
    // Update UI
    if (uiManager != nullptr) {
        uiManager->setUIPosition(sceneRect());
        uiManager->updateUI();
    }
}

void BattleScene::processMovement() {
    Scene::processMovement();
    // Movement is now handled in updatePhysics()
}

void BattleScene::processPicking() {
    Scene::processPicking();
    
    // Check picking for player 1
    if (player1 != nullptr && player1->isPicking()) {
        // Check for armor pickup first
        auto mountable = findNearestUnmountedMountable(player1->pos(), 100.);
        if (mountable != nullptr) {
            spareArmor = dynamic_cast<Armor *>(pickupMountable(player1, mountable));
        }
        
        // Check for item drops
        ItemDrop* nearestDrop = findNearestItemDrop(player1->pos(), 80.0);
        if (nearestDrop != nullptr && nearestDrop->canBePickedUp()) {
            nearestDrop->onPickedUp(player1);
        }
    }
    
    // Check picking for player 2
    if (player2 != nullptr && player2->isPicking()) {
        // Check for armor pickup first
        auto mountable = findNearestUnmountedMountable(player2->pos(), 100.);
        if (mountable != nullptr) {
            spareArmor = dynamic_cast<Armor *>(pickupMountable(player2, mountable));
        }
        
        // Check for item drops
        ItemDrop* nearestDrop = findNearestItemDrop(player2->pos(), 80.0);
        if (nearestDrop != nullptr && nearestDrop->canBePickedUp()) {
            nearestDrop->onPickedUp(player2);
        }
    }
}

Mountable *BattleScene::findNearestUnmountedMountable(const QPointF &pos, qreal distance_threshold) {
    Mountable *nearest = nullptr;
    qreal minDistance = distance_threshold;

    for (QGraphicsItem *item: items()) {
        if (auto mountable = dynamic_cast<Mountable *>(item)) {
            if (!mountable->isMounted()) {
                qreal distance = QLineF(pos, item->pos()).length();
                if (distance < minDistance) {
                    minDistance = distance;
                    nearest = mountable;
                }
            }
        }
    }

    return nearest;
}

ItemDrop* BattleScene::findNearestItemDrop(const QPointF& pos, qreal distance_threshold) {
    ItemDrop* nearest = nullptr;
    qreal minDistance = distance_threshold;

    for (QGraphicsItem* item : items()) {
        if (auto itemDrop = dynamic_cast<ItemDrop*>(item)) {
            qreal distance = QLineF(pos, item->pos()).length();
            if (distance < minDistance) {
                minDistance = distance;
                nearest = itemDrop;
            }
        }
    }

    return nearest;
}

Mountable *BattleScene::pickupMountable(Character *character, Mountable *mountable) {
    // Limitation: currently only supports armor
    if (auto armor = dynamic_cast<Armor *>(mountable)) {
        // 新的Armor系统返回的是Armor*，需要转换为Mountable*
        Armor* oldArmor = character->pickupArmor(armor);
        // 由于Armor不再继承Mountable，我们需要返回nullptr或处理转换
        // 对于这个特殊情况，我们返回原来的mountable（表示被替换的物品）
        return dynamic_cast<Mountable*>(oldArmor);
    }
    return nullptr;
}

void BattleScene::processTerrainEffects() {
    if (battlefield == nullptr) {
        return;
    }
    
    // Process terrain effects for player 1
    if (player1 != nullptr) {
        applyTerrainEffectsToPlayer(player1);
    }
    
    // Process terrain effects for player 2
    if (player2 != nullptr) {
        applyTerrainEffectsToPlayer(player2);
    }
}

void BattleScene::applyTerrainEffectsToPlayer(Character* player) {
    QPointF playerPos = player->pos();
    
    // Get terrain type at player position
    TerrainType terrainType = battlefield->getTerrainTypeAtPosition(playerPos);
    
    // Apply speed multiplier based on terrain
    float speedMultiplier = 1.0f;
    switch (terrainType) {
        case TerrainType::Ice:
            speedMultiplier = 1.5f; // 冰场速度增加50%
            break;
        case TerrainType::Grass:
        case TerrainType::Dirt:
        default:
            speedMultiplier = 1.0f; // 普通速度
            break;
    }
    
    // Set the terrain speed multiplier (不会影响增益效果)
    player->setTerrainSpeedMultiplier(speedMultiplier);
    
    // Handle grass hiding effect
    if (terrainType == TerrainType::Grass) {
        // 只有在草地上且蹲下时才隐身
        bool shouldBeHidden = player->isCrouching();
        player->setHidden(shouldBeHidden);
    } else {
        // 其他地形上不隐身
        player->setHidden(false);
    }
}

void BattleScene::handlePlatformCollision(Character* player) {
    if (battlefield == nullptr || player == nullptr) {
        return;
    }
    
    QPointF playerPos = player->pos();
    QPointF playerVelocity = player->getVelocity();
    
    // 角色的碰撞盒 (假设角色是32x32像素，中心在脚部)
    QRectF playerBounds(-16, -32, 32, 32);
    playerBounds.translate(playerPos);
    
    // 获取角色应该站立的地面高度
    qreal targetGroundHeight = battlefield->getGroundHeightAtPosition(playerPos);
    
    // 如果角色正在下降且到达或超过目标地面高度
    if (playerVelocity.y() >= 0 && playerPos.y() >= targetGroundHeight) {
        // 将角色放置在正确的地面高度上
        player->setPos(playerPos.x(), targetGroundHeight);
        player->setOnGround(true);
        
        // 停止垂直运动
        QPointF newVelocity = playerVelocity;
        newVelocity.setY(0);
        player->setVelocity(newVelocity);
        
        qDebug() << "Player" << player << "landed on ground at height" << targetGroundHeight;
    } else if (playerPos.y() < targetGroundHeight) {
        // 角色在空中
        player->setOnGround(false);
    }
    
    // 检查水平边界碰撞 (防止角色走出屏幕)
    QRectF sceneRect = this->sceneRect();
    if (playerPos.x() < sceneRect.left() + 16) {
        player->setPos(sceneRect.left() + 16, playerPos.y());
    } else if (playerPos.x() > sceneRect.right() - 16) {
        player->setPos(sceneRect.right() - 16, playerPos.y());
    }
    
    // 检查垂直边界 (防止角色掉到屏幕下方)
    if (playerPos.y() > sceneRect.bottom()) {
        // 重置到默认地面高度
        qreal defaultGroundHeight = battlefield->getFloorHeight();
        player->setPos(playerPos.x(), defaultGroundHeight);
        player->setOnGround(true);
        QPointF newVelocity = playerVelocity;
        newVelocity.setY(0);
        player->setVelocity(newVelocity);
    }
}

void BattleScene::checkGameEnd() {
    if (player1 == nullptr || player2 == nullptr) {
        return;
    }
    
    // Check if either player's health is zero or below
    if (player1->getHealth() <= 0) {
        gameEnded = true;
        gameWinner = "Player 2";
        showGameEndMessage("Player 2 Wins!");
        physicsTimer->stop(); // Stop game updates
    } else if (player2->getHealth() <= 0) {
        gameEnded = true;
        gameWinner = "Player 1";
        showGameEndMessage("Player 1 Wins!");
        physicsTimer->stop(); // Stop game updates
    }
}

void BattleScene::showGameEndMessage(const QString& winner) {
    // Show game end message through UI
    if (uiManager != nullptr) {
        uiManager->showGameEndMessage(winner);
    }
    
    qDebug() << "Game ended! Winner:" << winner;
}

void BattleScene::handleMeleeAttack(Character* attacker, const QPointF& attackDirection, float range, int damage, DamageType damageType) {
    if (attacker == nullptr || gameEnded) {
        return;
    }
    
    // 确定目标角色
    Character* target = nullptr;
    if (attacker == player1) {
        target = player2;
    } else if (attacker == player2) {
        target = player1;
    } else {
        return; // 未知攻击者
    }
    
    if (target == nullptr || target->getHealth() <= 0) {
        return;
    }
    
    // 计算攻击位置
    QPointF attackerPos = attacker->pos();
    QPointF targetPos = target->pos();
    QPointF attackPos = attackerPos + attackDirection * range;
    
    // 检查目标是否在攻击范围内
    float distance = QLineF(attackerPos, targetPos).length();
    if (distance <= range) {
        // 命中目标，使用新的带伤害类型的takeDamage方法
        target->takeDamage(damage, damageType);
        
        // 创建受击特效
        WeaponEffectsManager::instance().createImpactEffect(targetPos, this);
        
        qDebug() << "Melee hit! Damage type:" << static_cast<int>(damageType) << "Target health:" << target->getHealth();
        
        // 更新UI
        if (uiManager != nullptr) {
            uiManager->updateUI();
        }
    }
}

void BattleScene::resetGame() {
    qDebug() << "重置游戏...";
    
    // 重置游戏状态
    gameEnded = false;
    gameWinner = "";
    
    // 重置玩家生命值和武器
    if (player1 != nullptr) {
        player1->setHealth(100);  // 重置生命值到100
        player1->setPos(100, 400);  // 重置位置
        player1->setWeapon(new Fist(player1));  // 重置为默认武器，传递正确的parent
        player1->removeArmor();  // 移除护甲
        player1->clearAdrenalineEffect();  // 清除肾上腺素效果
        player1->clearSpeedBoost();  // 清除速度加成效果
    }
    
    if (player2 != nullptr) {
        player2->setHealth(100);  // 重置生命值到100
        player2->setPos(700, 400);  // 重置位置
        player2->setWeapon(new Fist(player2));  // 重置为默认武器，传递正确的parent
        player2->removeArmor();  // 移除护甲
        player2->clearAdrenalineEffect();  // 清除肾上腺素效果
        player2->clearSpeedBoost();  // 清除速度加成效果
    }
    
    // 清空场景中的掉落物品 - 使用更安全的方式
    QList<ItemDrop*> itemDropsToRemove;
    for (QGraphicsItem* item : items()) {
        ItemDrop* drop = dynamic_cast<ItemDrop*>(item);
        if (drop != nullptr) {
            itemDropsToRemove.append(drop);
        }
    }
    
    // 先从场景中移除，然后标记删除
    for (ItemDrop* drop : itemDropsToRemove) {
        if (items().contains(drop)) {
            removeItem(drop);  // 只移除，不删除内存
        }
    }
    
    // 重置UI显示
    if (uiManager != nullptr) {
        uiManager->showGameEndMessage("");  // 清除游戏结束消息
        uiManager->updateUI();
    }
    
    // 重启物品掉落系统
    if (dropManager != nullptr) {
        dropManager->stopDropSystem();
        dropManager->startDropSystem();
    }
    
    // 重启物理定时器
    if (physicsTimer != nullptr) {
        physicsTimer->start(16); // ~60 FPS physics updates
        lastPhysicsTime = QDateTime::currentMSecsSinceEpoch();
    }
    
    qDebug() << "游戏重置完成！";
}
