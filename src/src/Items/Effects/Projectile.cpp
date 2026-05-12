//
// Created by AI Assistant on 2025-01-19
//

#include <QDebug>
#include <QGraphicsScene>
#include "Projectile.h"

Projectile::Projectile(QGraphicsItem *parent, int playerId, const QPointF &startPos, const QPointF &direction)
    : QObject(), Item(parent, ""), playerId(playerId), velocity(direction * PROJECTILE_SPEED), active(true), elapsedTime(0) {
    
    // Load sprite
    loadSprite();
    
    // Set initial position
    setPos(startPos);
    setZValue(5); // Above characters
    
    // Setup timers
    setupTimer();
    
    qDebug() << "Projectile created for player" << playerId << "at position" << startPos;
}

Projectile::~Projectile() {
    if (updateTimer) {
        updateTimer->deleteLater();
    }
    if (lifetimeTimer) {
        lifetimeTimer->deleteLater();
    }
}

void Projectile::loadSprite() {
    QString spritePath;
    if (playerId == 1) {
        spritePath = ":/Items/Effects/projectile1.png";
    } else {
        spritePath = ":/Items/Effects/projectile2.png";
    }
    
    QPixmap projectileSprite(spritePath);
    if (projectileSprite.isNull()) {
        qDebug() << "Warning: Failed to load projectile sprite for player" << playerId;
        return;
    }
    
    spriteItem = new QGraphicsPixmapItem(projectileSprite, this);
    spriteItem->setScale(2.0); // Make projectile visible but not too big
    
    // Center the sprite
    QRectF bounds = projectileSprite.rect();
    spriteItem->setOffset(-bounds.width()/2, -bounds.height()/2);
}

void Projectile::setupTimer() {
    // Update timer for movement
    updateTimer = new QTimer(this);
    connect(updateTimer, &QTimer::timeout, this, &Projectile::updatePosition);
    updateTimer->start(16); // ~60 FPS
    
    // Lifetime timer for auto-destruction
    lifetimeTimer = new QTimer(this);
    connect(lifetimeTimer, &QTimer::timeout, this, &Projectile::onTimeout);
    lifetimeTimer->start(static_cast<int>(PROJECTILE_LIFETIME * 1000)); // Convert to milliseconds
}

void Projectile::updatePosition() {
    if (!active) return;
    
    // Update position based on velocity
    QPointF newPos = pos() + velocity * (16.0 / 1000.0); // 16ms frame time
    setPos(newPos);
    
    // Check bounds - remove if off screen
    if (scene()) {
        QRectF sceneRect = scene()->sceneRect();
        if (!sceneRect.contains(newPos)) {
            deactivate();
            return;
        }
    }
    
    elapsedTime += 16.0 / 1000.0;
}

void Projectile::onTimeout() {
    deactivate();
}

void Projectile::deactivate() {
    if (!active) return;
    
    active = false;
    updateTimer->stop();
    lifetimeTimer->stop();
    
    qDebug() << "Projectile deactivated for player" << playerId;
    
    // Remove from scene
    if (scene()) {
        scene()->removeItem(this);
    }
    
    // Schedule for deletion
    deleteLater();
}

bool Projectile::isActive() const {
    return active;
}

int Projectile::getPlayerId() const {
    return playerId;
}

QPointF Projectile::getVelocity() const {
    return velocity;
}
