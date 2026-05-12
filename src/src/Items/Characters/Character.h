//
// Created by gerw on 8/20/24.
//

#ifndef QT_PROGRAMMING_2024_CHARACTER_H
#define QT_PROGRAMMING_2024_CHARACTER_H

#include <QGraphicsEllipseItem>
#include <QGraphicsPixmapItem>
#include <QPixmap>
#include <QTimer>
#include "../HeadEquipments/HeadEquipment.h"
#include "../Armors/Armor.h"
#include "../LegEquipments/LegEquipment.h"
#include "../Item.h"

// Forward declarations
class Projectile;
class Weapon;
enum class DamageType;

enum class CharacterState {
    Standing,
    Crouching,
    Jumping,
    Falling
};

class Character : public Item {
public:
    explicit Character(QGraphicsItem *parent, int playerId = 1);

    // Input states
    [[nodiscard]] bool isLeftDown() const;
    void setLeftDown(bool leftDown);
    
    [[nodiscard]] bool isRightDown() const;
    void setRightDown(bool rightDown);
    
    [[nodiscard]] bool isJumpDown() const;
    void setJumpDown(bool jumpDown);
    
    [[nodiscard]] bool isCrouchDown() const;
    void setCrouchDown(bool crouchDown);
    
    [[nodiscard]] bool isCrouching() const { return currentState == CharacterState::Crouching; }
    
    [[nodiscard]] bool isFireDown() const;
    void setFireDown(bool fireDown);
    
    [[nodiscard]] bool isPickDown() const;
    void setPickDown(bool pickDown);

    // Movement and physics
    [[nodiscard]] const QPointF &getVelocity() const;
    void setVelocity(const QPointF &velocity);
    
    // Game logic
    void processInput();
    void updatePhysics(double deltaTime);
    void handleCollisions();
    
    // Combat
    void fire();
    
    // Equipment
    [[nodiscard]] bool isPicking() const;
    Armor* pickupArmor(Armor* newArmor);
    
    // Armor system
    [[nodiscard]] Armor* getCurrentArmor() const { return m_currentArmor; }
    void setArmor(Armor* newArmor);
    void removeArmor();
    int applyArmorProtection(int damage, DamageType damageType);
    
    // Weapon system
    [[nodiscard]] Weapon* getCurrentWeapon() const { return m_currentWeapon; }
    void setWeapon(Weapon* weapon);
    void attackWithCurrentWeapon();
    void updateWeaponPosition(); // 更新武器位置
    
    // Status
    [[nodiscard]] CharacterState getState() const;
    [[nodiscard]] bool isOnGround() const;
    void setOnGround(bool onGround);
    
    // Player info
    [[nodiscard]] int getPlayerId() const { return playerId; }
    
    // Health
    [[nodiscard]] int getHealth() const;
    [[nodiscard]] int getMaxHealth() const { return MAX_HEALTH; }
    void setHealth(int health);
    void takeDamage(int damage);  // 原有的takeDamage方法
    void takeDamage(int damage, DamageType damageType);  // 支持护甲的新takeDamage方法
    void heal(int amount);  // 治疗方法
    
    // Speed boost effects (for adrenaline)
    void applySpeedBoost(float multiplier, int durationMs);
    void clearSpeedBoost();
    QString getName() const { return QString("Player %1").arg(playerId); }
    
    // Adrenaline effect
    void applyAdrenalineEffect();
    bool hasAdrenalineEffect() const { return m_adrenalineActive; }
    void clearAdrenalineEffect(); // 重置肾上腺素效果
    
    // Terrain and visibility
    [[nodiscard]] bool isHidden() const { return m_isHidden; }
    void setHidden(bool hidden);
    
    // Speed multiplier for terrain effects
    [[nodiscard]] float getSpeedMultiplier() const { return speedMultiplier; }
    void setTerrainSpeedMultiplier(float multiplier) { 
        m_terrainSpeedMultiplier = multiplier;
        updateTotalSpeedMultiplier();
    }
    
    // Constants
    static constexpr double MOVE_SPEED = 200.0;  // pixels per second
    static constexpr double JUMP_SPEED = 400.0;  // pixels per second upward
    static constexpr double GRAVITY = 800.0;     // pixels per second squared
    static constexpr double MAX_FALL_SPEED = 600.0;
    static constexpr int MAX_HEALTH = 100;

protected:
    HeadEquipment *headEquipment{};
    LegEquipment *legEquipment{};
    Armor *armor{};  // 保持老的armor成员兼容性
    
    // New armor system  
    Armor *m_currentArmor{};  // 新的护甲系统成员
    
    // Weapon system
    Weapon *m_currentWeapon{};
    
    // Physics
    QPointF velocity{};
    bool onGround = true;
    
    // Input states
    bool leftDown = false;
    bool rightDown = false; 
    bool jumpDown = false;
    bool crouchDown = false;
    bool fireDown = false;
    bool pickDown = false;
    
    // Previous input states for edge detection
    bool lastJumpDown = false;
    bool lastPickDown = false;
    bool lastFireDown = false;
    
    // Character state
    CharacterState currentState = CharacterState::Standing;
    bool picking = false;
    
    // Facing direction: true = right (walk_1), false = left (walk_2)
    bool facingRight = true;
    
    // Combat
    int health = MAX_HEALTH;
    int playerId = 1;  // 1 for player 1, 2 for player 2
    
    // Adrenaline effect
    bool m_adrenalineActive = false;
    qint64 m_adrenalineStartTime = 0;
    
    // Speed boost effect
    bool m_speedBoostActive = false;
    float m_speedBoostMultiplier = 1.0f;
    qint64 m_speedBoostStartTime = 0;
    int m_speedBoostDuration = 0;
    
    static const int ADRENALINE_DURATION = 10000;  // 10秒
    static const int ADRENALINE_HEAL_RATE = 2;      // 每秒回血量
    
    // Terrain effects
    bool m_isHidden = false;  // 草地隐身状态
    float speedMultiplier = 1.0f;  // 总速度倍数
    float m_terrainSpeedMultiplier = 1.0f;  // 地形速度倍数
    float m_boostSpeedMultiplier = 1.0f;    // 增益速度倍数
    
    // Helper method to update total speed multiplier
    void updateTotalSpeedMultiplier() {
        speedMultiplier = m_terrainSpeedMultiplier * m_boostSpeedMultiplier;
    }
    
    // Visual representation
    QGraphicsPixmapItem *spriteItem;
    
    // Sprite animations
    QPixmap idleSprite;
    QPixmap walkSprite1;
    QPixmap walkSprite2; 
    QPixmap jumpSprite;
    QPixmap crouchSprite;
    QPixmap fallSprite;
    
    // Animation state
    mutable bool walkAnimFrame = false; // false = frame 1, true = frame 2
    mutable int animationCounter = 0;  // For timing animation frames
    
private:
    void updateVisualState();
    void loadSprites();
    void setupAnimation();
};

#endif //QT_PROGRAMMING_2024_CHARACTER_H
