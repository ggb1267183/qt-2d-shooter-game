//
// Created by gerw on 8/20/24.
//

#include <QTransform>
#include <QDebug>
#include <QtMath>
#include <QGraphicsScene>
#include <QDateTime>
#include "Character.h"
#include "../Effects/Projectile.h"
#include "../Weapons/Fist.h"

Character::Character(QGraphicsItem *parent, int playerId) 
    : Item(parent, ""), playerId(playerId), m_currentWeapon(nullptr) {
    
    // Load sprites first
    loadSprites();
    
    // Create visual representation using sprites
    spriteItem = new QGraphicsPixmapItem(idleSprite, this);
    spriteItem->setZValue(1);
    
    // Scale up the sprite to make it more visible
    spriteItem->setScale(6.0); // Make sprite 6x larger for better visibility
    
    // Center the sprite
    QRectF bounds = idleSprite.rect();
    spriteItem->setOffset(-bounds.width()/2, -bounds.height());
    
    // Set initial position
    setZValue(2);
    
    // Setup animation timer
    setupAnimation();
    
    // Initialize with fist weapon (default)
    setWeapon(new Fist(this));
}

// Input getters and setters
bool Character::isLeftDown() const { return leftDown; }
void Character::setLeftDown(bool leftDown) { this->leftDown = leftDown; }

bool Character::isRightDown() const { return rightDown; }
void Character::setRightDown(bool rightDown) { this->rightDown = rightDown; }

bool Character::isJumpDown() const { return jumpDown; }
void Character::setJumpDown(bool jumpDown) { this->jumpDown = jumpDown; }

bool Character::isCrouchDown() const { return crouchDown; }
void Character::setCrouchDown(bool crouchDown) { this->crouchDown = crouchDown; }

bool Character::isFireDown() const { return fireDown; }
void Character::setFireDown(bool fireDown) { this->fireDown = fireDown; }

bool Character::isPickDown() const { return pickDown; }
void Character::setPickDown(bool pickDown) { this->pickDown = pickDown; }

// Physics
const QPointF &Character::getVelocity() const { return velocity; }
void Character::setVelocity(const QPointF &velocity) { this->velocity = velocity; }

CharacterState Character::getState() const { return currentState; }

bool Character::isOnGround() const { return onGround; }
void Character::setOnGround(bool onGround) { this->onGround = onGround; }

// Health
int Character::getHealth() const { return health; }
void Character::setHealth(int health) { this->health = health; }

void Character::takeDamage(int damage) {
    health = qMax(0, health - damage);
    qDebug() << "Player" << playerId << "took" << damage << "damage. Health:" << health;
}

void Character::heal(int amount) {
    health = qMin(MAX_HEALTH, health + amount);
    qDebug() << "Player" << playerId << "healed" << amount << "HP. Health:" << health;
}

void Character::applySpeedBoost(float multiplier, int durationMs) {
    // 清除之前的速度加成
    clearSpeedBoost();
    
    qDebug() << "Player" << playerId << "申请速度加成前 总速度倍数:" << speedMultiplier;
    
    m_speedBoostActive = true;
    m_speedBoostMultiplier = multiplier;
    m_speedBoostStartTime = QDateTime::currentMSecsSinceEpoch();
    m_speedBoostDuration = durationMs;
    
    // 更新增益速度倍数
    m_boostSpeedMultiplier *= multiplier;
    updateTotalSpeedMultiplier();
    
    qDebug() << "Player" << playerId << "获得" << multiplier << "倍速度加成，持续" << durationMs/1000 << "秒";
    qDebug() << "Player" << playerId << "申请速度加成后 总速度倍数:" << speedMultiplier;
}

void Character::clearSpeedBoost() {
    if (m_speedBoostActive) {
        qDebug() << "Player" << playerId << "清除速度加成前 总速度倍数:" << speedMultiplier << "加成倍数:" << m_speedBoostMultiplier;
        
        // 恢复增益速度倍数
        m_boostSpeedMultiplier /= m_speedBoostMultiplier;
        m_speedBoostActive = false;
        m_speedBoostMultiplier = 1.0f;
        updateTotalSpeedMultiplier();
        
        qDebug() << "Player" << playerId << "速度加成效果结束，总速度倍数:" << speedMultiplier;
    }
}

// 已弃用 - 现在统一使用applySpeedBoost系统
void Character::applyAdrenalineEffect() {
    // 这个方法已被弃用，现在通过ItemDrop调用applySpeedBoost
    qDebug() << "Player" << playerId << "applyAdrenalineEffect已弃用，请使用applySpeedBoost";
}

// 已弃用 - 现在统一使用clearSpeedBoost系统  
void Character::clearAdrenalineEffect() {
    if (m_adrenalineActive) {
        m_adrenalineActive = false;
        m_adrenalineStartTime = 0;
        
        qDebug() << "Player" << playerId << "clearAdrenalineEffect已弃用，请使用clearSpeedBoost";
    }
}

void Character::setHidden(bool hidden) {
    m_isHidden = hidden;
    // 调整角色透明度来表示隐身状态
    if (spriteItem) {
        spriteItem->setOpacity(hidden ? 0.3 : 1.0);
    }
}

void Character::processInput() {
    QPointF newVelocity = velocity;
    
    // Handle crouching first as it affects other movements
    if (crouchDown) {
        currentState = CharacterState::Crouching;
        // In crouch mode, can't move horizontally or jump
        newVelocity.setX(0);
    } else {
                // Horizontal movement (only if not crouching)
        if (leftDown && rightDown) {
            // Both keys pressed - no movement
            newVelocity.setX(0);
        } else if (leftDown) {
            newVelocity.setX(-MOVE_SPEED * speedMultiplier);  // Apply terrain speed multiplier
            // Set facing direction to left
            facingRight = false;
            updateWeaponPosition(); // 更新武器位置
            if (speedMultiplier != 1.0f) {
                qDebug() << "Player" << playerId << "向左移动，当前速度倍数:" << speedMultiplier;
            }
        } else if (rightDown) {
            newVelocity.setX(MOVE_SPEED * speedMultiplier);   // Apply terrain speed multiplier
            // Set facing direction to right
            facingRight = true;
            updateWeaponPosition(); // 更新武器位置
            if (speedMultiplier != 1.0f) {
                qDebug() << "Player" << playerId << "向右移动，当前速度倍数:" << speedMultiplier;
            }
        } else {
            newVelocity.setX(0);
        }
        
        // Update state based on ground contact
        if (onGround) {
            currentState = CharacterState::Standing;
        }
    }
    
    // Jumping (only if on ground and not crouching)
    if (jumpDown && !lastJumpDown && onGround && !crouchDown) {
        newVelocity.setY(-JUMP_SPEED);
        onGround = false;
        currentState = CharacterState::Jumping;
        qDebug() << "Player" << playerId << "jumped!";
    }
    
    // Shooting
    if (fireDown && !lastFireDown) {
        fire();
    }
    
    // Picking up items
    if (pickDown && !lastPickDown) {
        picking = true;
        qDebug() << "Player" << playerId << "trying to pick up item";
    } else {
        picking = false;
    }
    
    // Store previous states for edge detection
    lastJumpDown = jumpDown;
    lastPickDown = pickDown;
    lastFireDown = fireDown;
    
    setVelocity(newVelocity);
    updateVisualState();
}

void Character::updatePhysics(double deltaTime) {
    // 检查护甲状态
    if (m_currentArmor && !m_currentArmor->isValid()) {
        qDebug() << "玩家" << playerId << "的" << m_currentArmor->getName() << "耐久度耗尽，自动移除";
        removeArmor();
    }
    
    // 检查速度加成效果
    if (m_speedBoostActive) {
        qint64 currentTime = QDateTime::currentMSecsSinceEpoch();
        if (currentTime - m_speedBoostStartTime > m_speedBoostDuration) {
            // 速度加成效果结束
            clearSpeedBoost();
        }
    }
    
    QPointF newVelocity = velocity;
    
    // Apply gravity if not on ground
    if (!onGround) {
        newVelocity.setY(velocity.y() + GRAVITY * deltaTime);
        
        // Cap falling speed
        if (newVelocity.y() > MAX_FALL_SPEED) {
            newVelocity.setY(MAX_FALL_SPEED);
        }
        
        // Update state based on vertical velocity
        if (newVelocity.y() > 0) {
            currentState = CharacterState::Falling;
        }
    }
    
    setVelocity(newVelocity);
    
    // Update position
    QPointF newPos = pos() + velocity * deltaTime;
    
    // 碰撞检测将在BattleScene中处理，这里只更新位置
    setPos(newPos);
}

void Character::fire() {
    // Use the new weapon system instead of projectiles
    attackWithCurrentWeapon();
}

void Character::setWeapon(Weapon* weapon) {
    // Remove old weapon
    if (m_currentWeapon != nullptr) {
        delete m_currentWeapon;
    }
    
    // Set new weapon
    m_currentWeapon = weapon;
    if (m_currentWeapon != nullptr) {
        m_currentWeapon->setParentItem(this);
        // 确保武器图像加载完成
        m_currentWeapon->loadWeaponSprite();
        
        // 设置武器在角色手中的位置
        if (facingRight) {
            m_currentWeapon->setPos(15, 0); // 右手位置
        } else {
            m_currentWeapon->setPos(-15, 0); // 左手位置
        }
        m_currentWeapon->setVisible(true); // 显示武器
        m_currentWeapon->setZValue(50); // 确保武器显示在角色前面，增加Z值
        
        qDebug() << "武器设置完成，位置:" << m_currentWeapon->pos() << "可见性:" << m_currentWeapon->isVisible();
    }
}

void Character::updateWeaponPosition() {
    if (m_currentWeapon != nullptr) {
        if (facingRight) {
            m_currentWeapon->setPos(15, 0); // 右手位置
        } else {
            m_currentWeapon->setPos(-15, 0); // 左手位置
        }
    }
}

void Character::attackWithCurrentWeapon() {
    if (m_currentWeapon == nullptr) {
        qDebug() << "No weapon equipped!";
        return;
    }
    
    if (!m_currentWeapon->canAttack()) {
        qDebug() << "Weapon on cooldown or cannot attack";
        return;
    }
    
    // Determine attack direction based on character facing direction
    QPointF attackDirection = facingRight ? QPointF(1.0, 0.0) : QPointF(-1.0, 0.0);
    
    // Attack with current weapon
    m_currentWeapon->attack(this, attackDirection);
    
    qDebug() << "Player" << playerId << "attacked with" << m_currentWeapon->getName();
}

void Character::handleCollisions() {
    // TODO: Implement collision detection with platforms and other objects
}

bool Character::isPicking() const { return picking; }

Armor* Character::pickupArmor(Armor* newArmor) {
    if (!picking) return nullptr;
    
    // 使用新的护甲系统
    Armor* oldArmor = m_currentArmor;
    
    // 直接设置新护甲（setArmor会自动处理旧护甲的移除）
    setArmor(newArmor);
    
    qDebug() << "Player" << playerId << "picked up armor";
    return oldArmor;
}

void Character::updateVisualState() {
    if (!spriteItem) return;
    
    // Update sprite based on current state
    QPixmap currentSprite;
    switch (currentState) {
        case CharacterState::Crouching:
            currentSprite = crouchSprite;
            break;
        case CharacterState::Jumping:
            currentSprite = jumpSprite;
            break;
        case CharacterState::Falling:
            currentSprite = fallSprite;
            break;
        case CharacterState::Standing:
        default:
            // Check if moving for walk animation
            if (qAbs(velocity.x()) > 1.0) {
                // Walking - use correct sprite based on direction
                if (facingRight) {
                    // Moving right - use walk_1 (向右)
                    currentSprite = walkSprite1;
                } else {
                    // Moving left - use walk_2 (向左)  
                    currentSprite = walkSprite2;
                }
            } else {
                // Standing still
                currentSprite = idleSprite;
                animationCounter = 0;
            }
            break;
    }
    
    // Update the sprite
    spriteItem->setPixmap(currentSprite);
    
    // Re-center the sprite
    QRectF bounds = currentSprite.rect();
    spriteItem->setOffset(-bounds.width()/2, -bounds.height());
}

void Character::loadSprites() {
    QString basePath;
    if (playerId == 1) {
        basePath = ":/Items/Characters/Player1/";
    } else {
        // Player 2 now has its own sprites
        basePath = ":/Items/Characters/Player2/";
    }
    
    idleSprite.load(basePath + "idle.png");
    walkSprite1.load(basePath + "walk_1.png");
    walkSprite2.load(basePath + "walk_2.png");
    jumpSprite.load(basePath + "jump.png");
    crouchSprite.load(basePath + "crouch.png");
    fallSprite.load(basePath + "fall.png");
    
    // Verify sprites loaded
    if (idleSprite.isNull()) {
        qDebug() << "Warning: Failed to load idle sprite for player" << playerId;
    } else {
        qDebug() << "Successfully loaded sprites for player" << playerId;
    }
}

void Character::setupAnimation() {
    // We'll handle animation in updateVisualState instead of using QTimer
    // since Character is not a QObject subclass
}

// 护甲系统实现
void Character::setArmor(Armor* newArmor) {
    // 移除当前护甲
    if (m_currentArmor) {
        removeArmor();
    }
    
    // 设置新护甲
    m_currentArmor = newArmor;
    if (m_currentArmor) {
        m_currentArmor->setParentItem(this);
        
        // 根据护甲类型调整位置
        if (m_currentArmor->getType() == ArmorType::Hat || 
            m_currentArmor->getType() == ArmorType::Helmet) {
            // 帽子和头盔放在角色头上
            m_currentArmor->setPos(-10, -45); // 头部位置
            m_currentArmor->setScale(0.8);     // 适当缩放
        } else {
            // 其他护甲放在身体上
            m_currentArmor->setPos(-10, -25); 
            m_currentArmor->setScale(0.6);     
        }
        
        m_currentArmor->setZValue(1.5); // 显示在角色上方但低于武器
        qDebug() << "玩家" << playerId << "装备了" << m_currentArmor->getName();
    }
}

void Character::removeArmor() {
    if (m_currentArmor) {
        qDebug() << "玩家" << playerId << "移除了" << m_currentArmor->getName();
        m_currentArmor->setParentItem(nullptr);
        delete m_currentArmor;
        m_currentArmor = nullptr;
    }
}

int Character::applyArmorProtection(int damage, DamageType damageType) {
    if (!m_currentArmor || !m_currentArmor->isValid()) {
        // 没有护甲或护甲已损坏，直接受到全部伤害
        return damage;
    }
    
    // 通过护甲计算伤害减免
    int finalDamage = m_currentArmor->calculateDamageReduction(damage, damageType);
    
    // 护甲伤害在calculateDamageReduction中已经处理（如头盔的takeDamage调用）
    
    return finalDamage;
}

// 重载takeDamage方法支持伤害类型和护甲
void Character::takeDamage(int damage, DamageType damageType) {
    // 通过护甲计算实际伤害
    int finalDamage = applyArmorProtection(damage, damageType);
    
    // 应用伤害
    health = qMax(0, health - finalDamage);
    qDebug() << "Player" << playerId << "原始伤害:" << damage << "护甲后伤害:" << finalDamage << "剩余生命值:" << health;
}

