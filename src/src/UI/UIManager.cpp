#include "UIManager.h"
#include "../Items/Characters/Character.h"
#include <QPainter>
#include <QGraphicsScene>
#include <QDebug>

UIManager::UIManager(QGraphicsItem* parent)
    : QGraphicsPixmapItem(parent)
    , m_player1(nullptr)
    , m_player2(nullptr)
    , m_player1HealthPos(20, 20)
    , m_player2HealthPos(20, 60)
    , m_controlsHintPos(20, 120)
    , m_showControlsHint(false)  // 默认不显示控制提示
    , m_showGameEndMessage(false)
    , m_gameEndMessage("")
{
    // 加载UI纹理资源
    m_healthBarTexture = QPixmap(":/Items/UI/health_bar.png.png");
    m_controlsHintTexture = QPixmap(":/Items/UI/controls_hint.png");
    
    if (m_healthBarTexture.isNull()) {
        qDebug() << "Warning: Could not load health bar texture";
    }
    
    if (m_controlsHintTexture.isNull()) {
        qDebug() << "Warning: Could not load controls hint texture";
    }
    
    // 确保UI始终在最前面显示
    setZValue(1000);
    
    // 初始化UI
    redrawUI();
}

void UIManager::setPlayer1(Character* player1)
{
    m_player1 = player1;
}

void UIManager::setPlayer2(Character* player2)
{
    m_player2 = player2;
}

void UIManager::updateUI()
{
    redrawUI();
}

void UIManager::showControlsHint(bool show)
{
    m_showControlsHint = show;
    redrawUI();
}

void UIManager::showGameEndMessage(const QString& winner)
{
    if (winner.isEmpty()) {
        // 如果winner为空，则清除游戏结束消息
        m_showGameEndMessage = false;
        m_gameEndMessage = "";
    } else {
        m_showGameEndMessage = true;
        m_gameEndMessage = winner;
    }
    redrawUI();
}

void UIManager::setUIPosition(const QRectF& sceneRect)
{
    // 将UI定位在场景的左上角
    setPos(sceneRect.left(), sceneRect.top());
    
    // 更新各个UI元素的相对位置
    m_player1HealthPos = QPointF(20, 20);
    m_player2HealthPos = QPointF(20, 60);
    
    // 计算控制提示面板的位置 - 放在左上方，与窗口左边对齐，恢复之前的高度
    m_controlsHintPos = QPointF(20, 20); // 与玩家1生命值条同一水平线
}

QPixmap UIManager::createHealthBar(float healthPercentage, const QColor& color)
{
    QPixmap healthBar(HEALTH_BAR_WIDTH, HEALTH_BAR_HEIGHT);
    healthBar.fill(Qt::transparent);
    
    QPainter painter(&healthBar);
    painter.setRenderHint(QPainter::Antialiasing);
    
    // 绘制背景 (深灰色边框)
    painter.setPen(QPen(QColor(100, 100, 100), 2));
    painter.setBrush(QColor(50, 50, 50));
    painter.drawRect(1, 1, HEALTH_BAR_WIDTH - 2, HEALTH_BAR_HEIGHT - 2);
    
    // 绘制生命值填充
    if (healthPercentage > 0) {
        int fillWidth = static_cast<int>((HEALTH_BAR_WIDTH - 4) * healthPercentage);
        painter.setBrush(color);
        painter.setPen(Qt::NoPen);
        painter.drawRect(2, 2, fillWidth, HEALTH_BAR_HEIGHT - 4);
    }
    
    return healthBar;
}

void UIManager::redrawUI()
{
    // 创建一个足够大的画布来容纳所有UI元素
    QPixmap uiCanvas(1280, 720);  // 使用游戏窗口的实际尺寸
    uiCanvas.fill(Qt::transparent);
    
    QPainter painter(&uiCanvas);
    painter.setRenderHint(QPainter::Antialiasing);
    
    // 绘制玩家1生命值条
    if (m_player1) {
        float health1 = m_player1->getHealth() / 100.0f; // 假设最大生命值为100
        QPixmap healthBar1 = createHealthBar(health1, QColor(255, 100, 100)); // 红色
        painter.drawPixmap(m_player1HealthPos, healthBar1);
        
        // 绘制玩家1标签
        painter.setPen(QColor(100, 150, 255)); // 蓝色文字
        painter.setFont(QFont("Arial", 12, QFont::Bold));
        painter.drawText(m_player1HealthPos + QPointF(0, -5), "Player 1");
    }
    
    // 绘制玩家2生命值条
    if (m_player2) {
        float health2 = m_player2->getHealth() / 100.0f; // 假设最大生命值为100
        QPixmap healthBar2 = createHealthBar(health2, QColor(100, 255, 100)); // 绿色
        painter.drawPixmap(m_player2HealthPos, healthBar2);
        
        // 绘制玩家2标签
        painter.setPen(QColor(100, 255, 150)); // 绿色文字
        painter.setFont(QFont("Arial", 12, QFont::Bold));
        painter.drawText(m_player2HealthPos + QPointF(0, -5), "Player 2");
    }
    
    // 在右上角绘制F1提示文字
    painter.setPen(QColor(255, 255, 255, 180)); // 半透明白色文字
    painter.setFont(QFont("Arial", 14, QFont::Bold)); // 增大字体并加粗
    QPointF f1HintPos(uiCanvas.width() - 180, 20); // 稍微调整位置以适应更大文字
    painter.drawText(f1HintPos, "按F1显示操作说明");
    
    // 绘制控制提示
    if (m_showControlsHint) {
        if (!m_controlsHintTexture.isNull()) {
            // 如果有纹理，使用纹理
            painter.drawPixmap(m_controlsHintPos, m_controlsHintTexture);
        } else {
            // 如果没有纹理，绘制文字版控制说明
            painter.setPen(QColor(255, 255, 255));
            painter.setBrush(QColor(0, 0, 0, 150)); // 半透明黑色背景
            
            // 绘制背景框 - 增大高度以容纳地形说明
            QRectF controlsRect(m_controlsHintPos.x() - 10, m_controlsHintPos.y() - 10, 380, 240);
            painter.drawRoundedRect(controlsRect, 5, 5);
            
            // 绘制控制说明文字
            painter.setFont(QFont("Arial", 11, QFont::Bold));
            painter.setPen(QColor(255, 255, 255));
            
            QPointF textPos = m_controlsHintPos;
            painter.drawText(textPos, "游戏操作说明:");
            textPos.setY(textPos.y() + 25);
            
            painter.setFont(QFont("Arial", 9));
            painter.setPen(QColor(100, 150, 255)); // 蓝色
            painter.drawText(textPos, "玩家1 (蓝色):");
            textPos.setY(textPos.y() + 18);
            painter.setPen(QColor(255, 255, 255));
            painter.drawText(textPos, "WASD - 移动/跳跃");
            textPos.setY(textPos.y() + 15);
            painter.drawText(textPos, "S - 蹲下/拾取");
            textPos.setY(textPos.y() + 15);
            painter.drawText(textPos, "F - 射击");
            textPos.setY(textPos.y() + 25);
            
            painter.setPen(QColor(100, 255, 150)); // 绿色
            painter.drawText(textPos, "玩家2 (绿色):");
            textPos.setY(textPos.y() + 18);
            painter.setPen(QColor(255, 255, 255));
            painter.drawText(textPos, "方向键 - 移动/跳跃");
            textPos.setY(textPos.y() + 15);
            painter.drawText(textPos, "↓ - 蹲下/拾取");
            textPos.setY(textPos.y() + 15);
            painter.drawText(textPos, "H - 射击");
            textPos.setY(textPos.y() + 25);
            
            // 添加地形系统说明
            painter.setPen(QColor(255, 215, 0)); // 金黄色
            painter.drawText(textPos, "地形特效:");
            textPos.setY(textPos.y() + 18);
            painter.setPen(QColor(255, 255, 255));
            painter.drawText(textPos, "草地: 蹲下隐身 (仍可射击)");
            textPos.setY(textPos.y() + 15);
            painter.drawText(textPos, "冰场: 移动速度增加50%");
            textPos.setY(textPos.y() + 15);
            painter.drawText(textPos, "土地: 无特效");
        }
    }
    
    // 绘制游戏结束消息
    if (m_showGameEndMessage) {
        // 绘制半透明背景覆盖整个屏幕
        painter.setBrush(QColor(0, 0, 0, 180));
        painter.setPen(Qt::NoPen);
        painter.drawRect(0, 0, uiCanvas.width(), uiCanvas.height());
        
        // 绘制游戏结束消息
        painter.setFont(QFont("Arial", 48, QFont::Bold));
        painter.setPen(QColor(255, 255, 255));
        QRectF textRect(0, 0, uiCanvas.width(), uiCanvas.height());
        painter.drawText(textRect, Qt::AlignCenter, m_gameEndMessage);
        
        // 绘制重新开始提示
        painter.setFont(QFont("Arial", 24));
        painter.setPen(QColor(200, 200, 200));
        QRectF restartRect(0, uiCanvas.height()/2 + 100, uiCanvas.width(), 100);
        painter.drawText(restartRect, Qt::AlignCenter, "按ESC重新开始游戏");
    }
    
    // 设置最终的UI纹理
    setPixmap(uiCanvas);
}
