#ifndef WEAPONEFFECTS_H
#define WEAPONEFFECTS_H

#include <QGraphicsPixmapItem>
#include <QGraphicsScene>
#include <QTimer>
#include <QObject>
#include <QPointF>
#include <QString>
#include "../Weapons/Weapon.h"

class Character;

enum class EffectType {
    MuzzleFlash,      // 枪口火焰
    SlashEffect,      // 刀光特效
    ImpactEffect,     // 撞击特效
    ProjectileTrail,  // 弹道轨迹
    Explosion,        // 爆炸效果
    BloodSplatter,    // 血迹飞溅
    SmokeEffect,      // 烟雾效果
    ShockWave,        // 冲击波
    SparkEffect       // 火花特效
};

class WeaponEffect : public QObject, public QGraphicsPixmapItem {
    Q_OBJECT

public:
    explicit WeaponEffect(EffectType type, const QPointF& position, 
                         QGraphicsItem* parent = nullptr);
    ~WeaponEffect();

    // 设置特效参数
    void setDuration(int milliseconds);
    void setScale(float scale);
    void setRotation(float rotation);
    void setOpacity(float opacity);
    
    // 播放特效
    void play();
    void stop();
    
    // 特效类型
    EffectType getEffectType() const { return m_effectType; }

private slots:
    void updateAnimation();
    void onFinished();

private:
    void loadEffectSprite();
    void setupAnimation();
    
    EffectType m_effectType;
    QTimer* m_animationTimer;
    int m_duration;
    int m_currentFrame;
    int m_totalFrames;
    float m_initialOpacity;
    bool m_isPlaying;
};

// 专门的拳头特效类
class FistEffect : public QObject, public QGraphicsPixmapItem {
    Q_OBJECT

public:
    explicit FistEffect(int playerId, const QPointF& position, 
                       QGraphicsItem* parent = nullptr);
    ~FistEffect();

    void play();
    void stop();

private slots:
    void updateAnimation();
    void onFinished();

private:
    void loadFistSprite(int playerId);
    void setupAnimation();
    
    QTimer* m_animationTimer;
    int m_duration;
    int m_playerId;
    bool m_isPlaying;
    float m_initialOpacity;
};

// 小刀攻击特效类
class KnifeSlashEffect : public QObject, public QGraphicsPixmapItem {
    Q_OBJECT

public:
    explicit KnifeSlashEffect(const QPointF& position, const QPointF& direction,
                              QGraphicsItem* parent = nullptr);
    ~KnifeSlashEffect();

    void play();
    void stop();

private slots:
    void updateAnimation();
    void onFinished();

private:
    void loadKnifeSlashSprite();
    void setupAnimation();
    
    QTimer* m_animationTimer;
    int m_duration;
    QPointF m_direction;
    bool m_isPlaying;
    float m_initialOpacity;
};

class WeaponEffectsManager : public QObject {
    Q_OBJECT

public:
    static WeaponEffectsManager& instance();
    
    // 创建武器特效
    void createMuzzleFlash(const QPointF& position, WeaponType weaponType, QGraphicsScene* scene);
    void createSlashEffect(const QPointF& position, const QPointF& direction, QGraphicsScene* scene);
    void createImpactEffect(const QPointF& position, QGraphicsScene* scene);
    void createProjectileTrail(const QPointF& startPos, const QPointF& endPos, WeaponType weaponType, QGraphicsScene* scene);
    void createExplosionEffect(const QPointF& position, QGraphicsScene* scene);
    void createBloodSplatter(const QPointF& position, QGraphicsScene* scene);
    
    // 为特定武器创建特效
    void createFistEffects(Character* attacker, const QPointF& direction, QGraphicsScene* scene);
    void createKnifeEffects(Character* attacker, const QPointF& direction, QGraphicsScene* scene);
    void createBallEffects(const QPointF& position, QGraphicsScene* scene);
    void createRifleEffects(Character* attacker, const QPointF& direction, QGraphicsScene* scene);
    void createSniperRifleEffects(Character* attacker, const QPointF& direction, QGraphicsScene* scene);
    
    // 专门的拳头攻击特效 - 根据角色ID选择不同特效
    void createFistImpactEffect(int playerId, const QPointF& position, QGraphicsScene* scene);
    void createFistSwingEffect(const QPointF& position, QGraphicsScene* scene);
    
    // 专门的小刀攻击特效
    void createKnifeSlashEffect(const QPointF& position, const QPointF& direction, QGraphicsScene* scene);

private:
    WeaponEffectsManager() = default;
    ~WeaponEffectsManager() = default;
    WeaponEffectsManager(const WeaponEffectsManager&) = delete;
    WeaponEffectsManager& operator=(const WeaponEffectsManager&) = delete;
    
    WeaponEffect* createEffect(EffectType type, const QPointF& position, QGraphicsScene* scene);
    QString getEffectSpritePath(EffectType type, WeaponType weaponType = WeaponType::Fist);
};

// 便捷的全局函数
namespace Effects {
    void playMuzzleFlash(const QPointF& pos, WeaponType weapon, QGraphicsScene* scene);
    void playSlashEffect(const QPointF& pos, const QPointF& dir, QGraphicsScene* scene);
    void playImpactEffect(const QPointF& pos, QGraphicsScene* scene);
    void playExplosion(const QPointF& pos, QGraphicsScene* scene);
    void playBloodSplatter(const QPointF& pos, QGraphicsScene* scene);
}

#endif // WEAPONEFFECTS_H
