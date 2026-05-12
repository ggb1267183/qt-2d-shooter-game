//
// Created by AI Assistant on 2025-01-19
//

#ifndef QT_PROGRAMMING_2024_PROJECTILE_H
#define QT_PROGRAMMING_2024_PROJECTILE_H

#include <QGraphicsPixmapItem>
#include <QObject>
#include <QTimer>
#include "../Item.h"

class Projectile : public QObject, public Item {
    Q_OBJECT

public:
    explicit Projectile(QGraphicsItem *parent, int playerId, const QPointF &startPos, const QPointF &direction);
    ~Projectile();

    // Movement and physics
    void updatePosition();
    bool isActive() const;
    void deactivate();
    
    // Properties
    int getPlayerId() const;
    QPointF getVelocity() const;
    
    // Constants
    static constexpr double PROJECTILE_SPEED = 500.0; // pixels per second
    static constexpr double PROJECTILE_LIFETIME = 3.0; // seconds

public slots:
    void onTimeout();

private:
    void loadSprite();
    void setupTimer();

    int playerId;
    QPointF velocity;
    QGraphicsPixmapItem *spriteItem;
    QTimer *updateTimer;
    QTimer *lifetimeTimer;
    bool active;
    double elapsedTime;
};

#endif //QT_PROGRAMMING_2024_PROJECTILE_H
