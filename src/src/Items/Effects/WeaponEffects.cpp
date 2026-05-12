#include "WeaponEffects.h"
#include "../Characters/Character.h"
#include <QDebug>
#include <QRandomGenerator>
#include <QGraphicsScene>
#include <QtMath>
#include <QPainter>
#include <cmath>

WeaponEffect::WeaponEffect(EffectType type, const QPointF& position, QGraphicsItem* parent)
    : QGraphicsPixmapItem(parent)
    , m_effectType(type)
    , m_animationTimer(new QTimer(this))
    , m_duration(500)  // 默认500毫秒
    , m_currentFrame(0)
    , m_totalFrames(1)
    , m_initialOpacity(1.0f)
    , m_isPlaying(false)
{
    setPos(position);
    setZValue(1500);  // 确保特效显示在最前面
    
    loadEffectSprite();
    setupAnimation();
}

WeaponEffect::~WeaponEffect() {
    if (m_animationTimer) {
        m_animationTimer->stop();
    }
}

void WeaponEffect::setDuration(int milliseconds) {
    m_duration = milliseconds;
}

void WeaponEffect::setScale(float scale) {
    QGraphicsPixmapItem::setScale(scale);
}

void WeaponEffect::setRotation(float rotation) {
    QGraphicsPixmapItem::setRotation(rotation);
}

void WeaponEffect::setOpacity(float opacity) {
    m_initialOpacity = opacity;
    QGraphicsPixmapItem::setOpacity(opacity);
}

void WeaponEffect::play() {
    if (m_isPlaying) return;
    
    m_isPlaying = true;
    m_currentFrame = 0;
    setOpacity(m_initialOpacity);
    m_animationTimer->start();
    
    qDebug() << "播放特效:" << static_cast<int>(m_effectType);
}

void WeaponEffect::stop() {
    if (!m_isPlaying) return;
    
    m_isPlaying = false;
    m_animationTimer->stop();
}

void WeaponEffect::updateAnimation() {
    if (!m_isPlaying) return;
    
    m_currentFrame++;
    
    // 简单的淡出动画
    float progress = static_cast<float>(m_currentFrame * m_animationTimer->interval()) / m_duration;
    if (progress >= 1.0f) {
        onFinished();
        return;
    }
    
    // 根据特效类型应用不同的动画效果
    switch (m_effectType) {
        case EffectType::MuzzleFlash:
        case EffectType::SlashEffect: {
            // 快速淡出
            float opacity = m_initialOpacity * (1.0f - progress);
            setOpacity(opacity);
            break;
        }
        case EffectType::ImpactEffect:
        case EffectType::SparkEffect: {
            // 缩放和淡出
            float scale = 1.0f + progress * 0.5f;
            float opacity = m_initialOpacity * (1.0f - progress);
            setScale(scale);
            setOpacity(opacity);
            break;
        }
        case EffectType::Explosion:
        case EffectType::ShockWave: {
            // 快速放大然后淡出
            float scale = 1.0f + progress * 2.0f;
            float opacity = m_initialOpacity * (1.0f - progress * progress);
            setScale(scale);
            setOpacity(opacity);
            break;
        }
        case EffectType::SmokeEffect: {
            // 缓慢淡出和上升
            float opacity = m_initialOpacity * (1.0f - progress);
            QPointF currentPos = pos();
            setPos(currentPos.x(), currentPos.y() - 2.0f);
            setOpacity(opacity);
            break;
        }
        default:
            // 默认淡出动画
            setOpacity(m_initialOpacity * (1.0f - progress));
            break;
    }
}

void WeaponEffect::onFinished() {
    stop();
    
    // 从场景中移除
    if (scene()) {
        scene()->removeItem(this);
    }
    
    // 自动销毁
    deleteLater();
    
    qDebug() << "特效播放完成并销毁";
}

void WeaponEffect::loadEffectSprite() {
    QString spritePath;
    
    // 根据特效类型加载对应的图片
    switch (m_effectType) {
        case EffectType::MuzzleFlash:
            spritePath = ":/Items/Effects/Weapons/muzzle_flash.png";
            break;
        case EffectType::SlashEffect:
            spritePath = ":/Items/Effects/Weapons/slash_effect.png";
            break;
        case EffectType::ImpactEffect:
            spritePath = ":/Items/Effects/Impact/hit_sparks.png";
            break;
        case EffectType::ProjectileTrail:
            spritePath = ":/Items/Effects/Weapons/bullet_trail.png";
            break;
        case EffectType::Explosion:
            spritePath = ":/Items/Effects/Weapons/explosion_impact.png";
            break;
        case EffectType::BloodSplatter:
            spritePath = ":/Items/Effects/Impact/blood_splatter.png";
            break;
        case EffectType::SmokeEffect:
            spritePath = ":/Items/Effects/Weapons/smoke_puff.png";
            break;
        case EffectType::ShockWave:
            spritePath = ":/Items/Effects/Weapons/Fist/punch_swing.png";
            break;
        case EffectType::SparkEffect:
            spritePath = ":/Items/Effects/Impact/hit_sparks.png";
            break;
    }
    
    QPixmap effectPixmap(spritePath);
    if (effectPixmap.isNull()) {
        // 如果加载失败，创建一个简单的彩色圆圈作为占位符
        effectPixmap = QPixmap(64, 64);
        effectPixmap.fill(Qt::transparent);
        
        QPainter painter(&effectPixmap);
        painter.setRenderHint(QPainter::Antialiasing);
        
        QColor effectColor;
        switch (m_effectType) {
            case EffectType::MuzzleFlash:
                effectColor = QColor(255, 200, 0, 200);  // 黄色
                break;
            case EffectType::SlashEffect:
                effectColor = QColor(200, 200, 255, 200); // 银白色
                break;
            case EffectType::ImpactEffect:
            case EffectType::SparkEffect:
                effectColor = QColor(255, 255, 0, 200);   // 亮黄色
                break;
            case EffectType::Explosion:
                effectColor = QColor(255, 100, 0, 200);   // 橙红色
                break;
            case EffectType::BloodSplatter:
                effectColor = QColor(200, 0, 0, 200);     // 深红色
                break;
            case EffectType::SmokeEffect:
                effectColor = QColor(150, 150, 150, 150); // 灰色
                break;
            case EffectType::ShockWave:
                effectColor = QColor(255, 255, 255, 100); // 半透明白色
                break;
            default:
                effectColor = QColor(255, 255, 255, 200); // 默认白色
                break;
        }
        
        painter.setBrush(effectColor);
        painter.setPen(Qt::NoPen);
        painter.drawEllipse(0, 0, 64, 64);
        
        qDebug() << "创建占位符特效，类型:" << static_cast<int>(m_effectType) << "路径:" << spritePath;
    } else {
        qDebug() << "成功加载特效素材:" << spritePath;
    }
    
    setPixmap(effectPixmap);
}

void WeaponEffect::setupAnimation() {
    connect(m_animationTimer, &QTimer::timeout, this, &WeaponEffect::updateAnimation);
    
    // 根据特效类型设置不同的更新间隔
    int interval = 16;  // 默认60FPS
    switch (m_effectType) {
        case EffectType::MuzzleFlash:
        case EffectType::SlashEffect:
            interval = 33;  // 30FPS，快速特效
            m_duration = 150;
            break;
        case EffectType::ImpactEffect:
        case EffectType::SparkEffect:
            interval = 16;  // 60FPS，流畅特效
            m_duration = 300;
            break;
        case EffectType::Explosion:
        case EffectType::ShockWave:
            interval = 16;  // 60FPS
            m_duration = 500;
            break;
        case EffectType::SmokeEffect:
            interval = 33;  // 30FPS，慢速特效
            m_duration = 1000;
            break;
        default:
            interval = 16;
            m_duration = 400;
            break;
    }
    
    m_animationTimer->setInterval(interval);
}

// WeaponEffectsManager 实现

WeaponEffectsManager& WeaponEffectsManager::instance() {
    static WeaponEffectsManager instance;
    return instance;
}

void WeaponEffectsManager::createMuzzleFlash(const QPointF& position, WeaponType weaponType, QGraphicsScene* scene) {
    WeaponEffect* effect = createEffect(EffectType::MuzzleFlash, position, scene);
    if (effect) {
        // 根据武器类型调整特效
        switch (weaponType) {
            case WeaponType::Rifle:
                effect->setScale(1.0f);
                effect->setDuration(150);
                break;
            case WeaponType::SniperRifle:
                effect->setScale(1.5f);
                effect->setDuration(200);
                break;
            default:
                break;
        }
        effect->play();
    }
}

void WeaponEffectsManager::createSlashEffect(const QPointF& position, const QPointF& direction, QGraphicsScene* scene) {
    WeaponEffect* effect = createEffect(EffectType::SlashEffect, position, scene);
    if (effect) {
        // 根据方向设置旋转角度
        float angle = qRadiansToDegrees(qAtan2(direction.y(), direction.x()));
        effect->setRotation(angle);
        effect->play();
    }
}

void WeaponEffectsManager::createImpactEffect(const QPointF& position, QGraphicsScene* scene) {
    WeaponEffect* effect = createEffect(EffectType::ImpactEffect, position, scene);
    if (effect) {
        effect->play();
    }
}

void WeaponEffectsManager::createProjectileTrail(const QPointF& startPos, const QPointF& endPos, WeaponType weaponType, QGraphicsScene* scene) {
    Q_UNUSED(startPos);
    Q_UNUSED(endPos);
    Q_UNUSED(weaponType);
    Q_UNUSED(scene);
    // TODO: 实现弹道轨迹特效
}

void WeaponEffectsManager::createExplosionEffect(const QPointF& position, QGraphicsScene* scene) {
    WeaponEffect* effect = createEffect(EffectType::Explosion, position, scene);
    if (effect) {
        effect->setScale(1.2f);
        effect->play();
    }
}

void WeaponEffectsManager::createBloodSplatter(const QPointF& position, QGraphicsScene* scene) {
    WeaponEffect* effect = createEffect(EffectType::BloodSplatter, position, scene);
    if (effect) {
        // 随机旋转血迹
        float randomRotation = QRandomGenerator::global()->bounded(360);
        effect->setRotation(randomRotation);
        effect->play();
    }
}

void WeaponEffectsManager::createFistEffects(Character* attacker, const QPointF& direction, QGraphicsScene* scene) {
    QPointF attackerPos = attacker->pos();
    // 调整特效位置：在攻击方向前方40像素，向上偏移15像素使其更贴近拳头位置
    QPointF effectPos = attackerPos + direction * 40 + QPointF(0, -15);
    
    // 获取角色ID，用于选择不同的拳头特效
    int playerId = attacker->getPlayerId();
    
    // 创建专门的拳头攻击特效
    createFistImpactEffect(playerId, effectPos, scene);
    
    // 创建冲击波特效
    createFistSwingEffect(effectPos, scene);
}

void WeaponEffectsManager::createKnifeEffects(Character* attacker, const QPointF& direction, QGraphicsScene* scene) {
    QPointF attackerPos = attacker->pos();
    QPointF effectPos = attackerPos + direction * 25;
    
    // 创建小刀攻击特效
    createKnifeSlashEffect(effectPos, direction, scene);
    
    // 创建金属闪光
    WeaponEffect* spark = createEffect(EffectType::SparkEffect, effectPos, scene);
    if (spark) {
        spark->setScale(0.6f);
        spark->play();
    }
}

void WeaponEffectsManager::createBallEffects(const QPointF& position, QGraphicsScene* scene) {
    // 创建爆炸效果
    createExplosionEffect(position, scene);
    
    // 创建冲击波
    WeaponEffect* shockwave = createEffect(EffectType::ShockWave, position, scene);
    if (shockwave) {
        shockwave->setOpacity(0.7f);
        shockwave->play();
    }
}

void WeaponEffectsManager::createRifleEffects(Character* attacker, const QPointF& direction, QGraphicsScene* scene) {
    QPointF attackerPos = attacker->pos();
    QPointF muzzlePos = attackerPos + direction * 20;
    
    // 创建枪口火焰
    createMuzzleFlash(muzzlePos, WeaponType::Rifle, scene);
    
    // 创建硝烟效果
    WeaponEffect* smoke = createEffect(EffectType::SmokeEffect, muzzlePos, scene);
    if (smoke) {
        smoke->setScale(0.8f);
        smoke->play();
    }
}

void WeaponEffectsManager::createSniperRifleEffects(Character* attacker, const QPointF& direction, QGraphicsScene* scene) {
    QPointF attackerPos = attacker->pos();
    QPointF muzzlePos = attackerPos + direction * 25;
    
    // 创建强烈的枪口火焰
    createMuzzleFlash(muzzlePos, WeaponType::SniperRifle, scene);
    
    // 创建更大的硝烟效果
    WeaponEffect* smoke = createEffect(EffectType::SmokeEffect, muzzlePos, scene);
    if (smoke) {
        smoke->setScale(1.2f);
        smoke->setDuration(1500);  // 更长的持续时间
        smoke->play();
    }
}

void WeaponEffectsManager::createFistImpactEffect(int playerId, const QPointF& position, QGraphicsScene* scene) {
    if (!scene) {
        qDebug() << "Warning: Cannot create fist impact effect - no scene";
        return;
    }
    
    FistEffect* fistEffect = new FistEffect(playerId, position);
    // 增大拳头攻击特效的尺寸
    fistEffect->setScale(1.3f);  // 增大到1.3倍
    scene->addItem(fistEffect);
    fistEffect->play();
    
    qDebug() << "创建玩家" << playerId << "的拳头攻击特效";
}

void WeaponEffectsManager::createFistSwingEffect(const QPointF& position, QGraphicsScene* scene) {
    WeaponEffect* swingEffect = createEffect(EffectType::ShockWave, position, scene);
    if (swingEffect) {
        swingEffect->setScale(0.5f);  // 缩小冲击波到0.5倍
        swingEffect->setOpacity(0.6f);  // 稍微降低透明度
        swingEffect->setDuration(250);  // 缩短持续时间让其更快消失
        swingEffect->play();
        
        qDebug() << "创建拳头冲击波特效";
    }
}

void WeaponEffectsManager::createKnifeSlashEffect(const QPointF& position, const QPointF& direction, QGraphicsScene* scene) {
    if (!scene) {
        qDebug() << "Warning: Cannot create knife slash effect - no scene";
        return;
    }
    
    // 创建小刀攻击特效
    KnifeSlashEffect* knifeEffect = new KnifeSlashEffect(position, direction);
    scene->addItem(knifeEffect);
    knifeEffect->play();
    
    qDebug() << "创建小刀攻击特效";
}

WeaponEffect* WeaponEffectsManager::createEffect(EffectType type, const QPointF& position, QGraphicsScene* scene) {
    if (!scene) {
        qDebug() << "Warning: Cannot create effect - no scene";
        return nullptr;
    }
    
    WeaponEffect* effect = new WeaponEffect(type, position);
    scene->addItem(effect);
    return effect;
}

QString WeaponEffectsManager::getEffectSpritePath(EffectType type, WeaponType weaponType) {
    Q_UNUSED(weaponType);  // TODO: 可以根据武器类型选择不同的特效
    
    switch (type) {
        case EffectType::MuzzleFlash:
            return ":/Items/Effects/Weapons/muzzle_flash.png";
        case EffectType::SlashEffect:
            return ":/Items/Effects/Weapons/slash_effect.png";
        case EffectType::ImpactEffect:
            return ":/Items/Effects/Impact/hit_sparks.png";
        case EffectType::Explosion:
            return ":/Items/Effects/Weapons/explosion_impact.png";
        case EffectType::BloodSplatter:
            return ":/Items/Effects/Impact/blood_splatter.png";
        case EffectType::SmokeEffect:
            return ":/Items/Effects/Weapons/smoke_puff.png";
        case EffectType::ShockWave:
            return ":/Items/Effects/Weapons/shockwave.png";
        case EffectType::SparkEffect:
            return ":/Items/Effects/Impact/hit_sparks.png";
        default:
            return "";
    }
}

// 便捷的全局函数实现
namespace Effects {
    void playMuzzleFlash(const QPointF& pos, WeaponType weapon, QGraphicsScene* scene) {
        WeaponEffectsManager::instance().createMuzzleFlash(pos, weapon, scene);
    }
    
    void playSlashEffect(const QPointF& pos, const QPointF& dir, QGraphicsScene* scene) {
        WeaponEffectsManager::instance().createSlashEffect(pos, dir, scene);
    }
    
    void playImpactEffect(const QPointF& pos, QGraphicsScene* scene) {
        WeaponEffectsManager::instance().createImpactEffect(pos, scene);
    }
    
    void playExplosion(const QPointF& pos, QGraphicsScene* scene) {
        WeaponEffectsManager::instance().createExplosionEffect(pos, scene);
    }
    
    void playBloodSplatter(const QPointF& pos, QGraphicsScene* scene) {
        WeaponEffectsManager::instance().createBloodSplatter(pos, scene);
    }
}

// FistEffect 类实现
FistEffect::FistEffect(int playerId, const QPointF& position, QGraphicsItem* parent)
    : QGraphicsPixmapItem(parent)
    , m_animationTimer(new QTimer(this))
    , m_duration(400)  // 400毫秒持续时间
    , m_playerId(playerId)
    , m_isPlaying(false)
    , m_initialOpacity(1.0f)
{
    setPos(position);
    setZValue(1500);  // 确保特效显示在最前面
    
    loadFistSprite(playerId);
    setupAnimation();
}

FistEffect::~FistEffect() {
    if (m_animationTimer) {
        m_animationTimer->stop();
    }
}

void FistEffect::play() {
    if (m_isPlaying) return;
    
    m_isPlaying = true;
    setOpacity(m_initialOpacity);
    m_animationTimer->start();
    
    qDebug() << "播放玩家" << m_playerId << "的拳头攻击特效";
}

void FistEffect::stop() {
    if (!m_isPlaying) return;
    
    m_isPlaying = false;
    m_animationTimer->stop();
}

void FistEffect::updateAnimation() {
    if (!m_isPlaying) return;
    
    static int frameCount = 0;
    frameCount++;
    
    // 计算动画进度
    float progress = static_cast<float>(frameCount * m_animationTimer->interval()) / m_duration;
    if (progress >= 1.0f) {
        onFinished();
        return;
    }
    
    // 缩放和淡出动画
    float scale = 1.0f + progress * 0.3f;  // 轻微放大
    float opacity = m_initialOpacity * (1.0f - progress);
    
    setScale(scale);
    setOpacity(opacity);
}

void FistEffect::onFinished() {
    stop();
    
    // 从场景中移除
    if (scene()) {
        scene()->removeItem(this);
    }
    
    // 自动销毁
    deleteLater();
    
    qDebug() << "拳头攻击特效播放完成并销毁";
}

void FistEffect::loadFistSprite(int playerId) {
    QString spritePath;
    
    // 根据玩家ID选择不同的拳头攻击特效
    if (playerId == 1) {
        spritePath = ":/Items/Effects/Weapons/Fist/punch_impact1.png";
    } else if (playerId == 2) {
        spritePath = ":/Items/Effects/Weapons/Fist/punch_impact2.png";
    } else {
        // 默认使用玩家1的特效
        spritePath = ":/Items/Effects/Weapons/Fist/punch_impact1.png";
    }
    
    QPixmap fistPixmap(spritePath);
    if (fistPixmap.isNull()) {
        // 如果加载失败，创建一个简单的占位符
        fistPixmap = QPixmap(64, 64);
        fistPixmap.fill(Qt::transparent);
        
        QPainter painter(&fistPixmap);
        painter.setRenderHint(QPainter::Antialiasing);
        
        // 根据玩家ID使用不同颜色
        QColor playerColor = (playerId == 1) ? QColor(100, 150, 255, 200) : QColor(100, 255, 150, 200);
        painter.setBrush(playerColor);
        painter.setPen(Qt::NoPen);
        painter.drawEllipse(8, 8, 48, 48);
        
        qDebug() << "创建拳头攻击占位符特效，玩家ID:" << playerId << "路径:" << spritePath;
    } else {
        qDebug() << "成功加载拳头攻击特效素材:" << spritePath;
    }
    
    setPixmap(fistPixmap);
}

void FistEffect::setupAnimation() {
    connect(m_animationTimer, &QTimer::timeout, this, &FistEffect::updateAnimation);
    m_animationTimer->setInterval(16);  // 60FPS
}

// KnifeSlashEffect 类实现
KnifeSlashEffect::KnifeSlashEffect(const QPointF& position, const QPointF& direction, QGraphicsItem* parent)
    : QObject(nullptr)
    , QGraphicsPixmapItem(parent)
    , m_animationTimer(new QTimer(this))
    , m_duration(300)  // 300毫秒持续时间
    , m_direction(direction)
    , m_isPlaying(false)
    , m_initialOpacity(1.0f)
{
    setPos(position);
    setZValue(1500);  // 确保特效显示在最前面
    
    loadKnifeSlashSprite();
    setupAnimation();
    
    // 根据攻击方向设置旋转角度
    float angle = qAtan2(direction.y(), direction.x()) * 180.0 / M_PI;
    setRotation(angle);
}

KnifeSlashEffect::~KnifeSlashEffect() {
    if (m_animationTimer) {
        m_animationTimer->stop();
    }
}

void KnifeSlashEffect::play() {
    if (m_isPlaying) return;
    
    m_isPlaying = true;
    setOpacity(m_initialOpacity);
    m_animationTimer->start();
    
    qDebug() << "播放小刀攻击特效";
}

void KnifeSlashEffect::stop() {
    if (!m_isPlaying) return;
    
    m_isPlaying = false;
    m_animationTimer->stop();
}

void KnifeSlashEffect::updateAnimation() {
    if (!m_isPlaying) return;
    
    static int frameCount = 0;
    frameCount++;
    
    // 计算动画进度
    float progress = static_cast<float>(frameCount * m_animationTimer->interval()) / m_duration;
    if (progress >= 1.0f) {
        onFinished();
        return;
    }
    
    // 快速淡出和轻微缩放动画
    float scale = 1.0f + progress * 0.2f;  // 轻微放大
    float opacity = m_initialOpacity * (1.0f - progress);
    
    setScale(scale);
    setOpacity(opacity);
}

void KnifeSlashEffect::onFinished() {
    stop();
    
    // 从场景中移除
    if (scene()) {
        scene()->removeItem(this);
    }
    
    // 自动销毁
    deleteLater();
    
    qDebug() << "小刀攻击特效播放完成并销毁";
}

void KnifeSlashEffect::loadKnifeSlashSprite() {
    QString spritePath = ":/Items/Effects/Weapons/Knife/slash_effect.png";
    
    QPixmap knifePixmap(spritePath);
    if (knifePixmap.isNull()) {
        // 如果加载失败，创建一个简单的刀光占位符
        knifePixmap = QPixmap(80, 20);
        knifePixmap.fill(Qt::transparent);
        
        QPainter painter(&knifePixmap);
        painter.setRenderHint(QPainter::Antialiasing);
        
        // 创建刀光效果
        QLinearGradient gradient(0, 0, 80, 0);
        gradient.setColorAt(0.0, QColor(255, 255, 255, 0));
        gradient.setColorAt(0.3, QColor(200, 200, 255, 200));
        gradient.setColorAt(0.7, QColor(200, 200, 255, 200));
        gradient.setColorAt(1.0, QColor(255, 255, 255, 0));
        
        painter.setBrush(gradient);
        painter.setPen(Qt::NoPen);
        painter.drawEllipse(0, 5, 80, 10);
        
        qDebug() << "创建小刀攻击占位符特效，路径:" << spritePath;
    } else {
        qDebug() << "成功加载小刀攻击特效素材:" << spritePath;
    }
    
    setPixmap(knifePixmap);
}

void KnifeSlashEffect::setupAnimation() {
    connect(m_animationTimer, &QTimer::timeout, this, &KnifeSlashEffect::updateAnimation);
    m_animationTimer->setInterval(16);  // 60FPS
}
