#ifndef UIMANAGER_H
#define UIMANAGER_H

#include <QGraphicsPixmapItem>
#include <QGraphicsScene>
#include <QPixmap>
#include <QPainter>

class Character;

class UIManager : public QGraphicsPixmapItem
{
public:
    explicit UIManager(QGraphicsItem* parent = nullptr);
    
    // 设置要监控的角色
    void setPlayer1(Character* player1);
    void setPlayer2(Character* player2);
    
    // 更新UI显示
    void updateUI();
    
    // 显示/隐藏控制提示
    void showControlsHint(bool show);
    
    // 设置UI在场景中的位置
    void setUIPosition(const QRectF& sceneRect);
    
    // 显示游戏结束消息
    void showGameEndMessage(const QString& winner);

private:
    Character* m_player1;
    Character* m_player2;
    
    // UI资源
    QPixmap m_healthBarTexture;
    QPixmap m_controlsHintTexture;
    
    // UI元素位置
    QPointF m_player1HealthPos;
    QPointF m_player2HealthPos;
    QPointF m_controlsHintPos;
    
    // 控制提示是否显示
    bool m_showControlsHint;
    
    // 游戏结束状态
    bool m_showGameEndMessage;
    QString m_gameEndMessage;
    
    // 生命值条尺寸
    static const int HEALTH_BAR_WIDTH = 200;
    static const int HEALTH_BAR_HEIGHT = 20;
    
    // 绘制生命值条
    QPixmap createHealthBar(float healthPercentage, const QColor& color);
    
    // 重绘UI
    void redrawUI();
};

#endif // UIMANAGER_H
