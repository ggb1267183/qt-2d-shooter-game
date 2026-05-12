#include "ItemDrop.h"
#include "../Characters/Character.h"
#include "../Weapons/Knife.h"
#include "../Weapons/Ball.h"
#include "../Weapons/Rifle.h"
#include "../Weapons/SniperRifle.h"
#include "../Armors/Hat.h"
#include "../Armors/Helmet.h"
#include <QGraphicsScene>
#include <QDebug>
#include <QFont>
#include <QBrush>
#include <QPen>
#include <QPainter>
#include <QtMath>
#include <QObject>
#include <QTimer>

ItemDrop::ItemDrop(DropType type, QGraphicsItem* parent)
    : QGraphicsPixmapItem(parent)
    , m_dropType(type)
    , m_isPickable(false)
    , m_dropTimer(new QTimer())
    , m_nameTag(nullptr)
{
    loadDropSprite();
    createNameTag();
    
    // 设置掉落物品的z值，确保在角色下方但在地面上方
    setZValue(10);
    
    // 延迟使物品可拾取（避免掉落时立即被拾取）
    QTimer::singleShot(500, [this]() {
        m_isPickable = true;
    });
    
    // 连接掉落动画定时器
    m_dropTimer->setInterval(50);  // 20FPS动画
    QObject::connect(m_dropTimer, &QTimer::timeout, [this]() {
        updateDropAnimation();
    });
}

void ItemDrop::loadDropSprite() {
    QPixmap dropIcon = getDropIcon();
    if (!dropIcon.isNull()) {
        setPixmap(dropIcon);
    } else {
        // 如果没有图标，创建一个简单的彩色方块
        QPixmap placeholder(32, 32);
        placeholder.fill(Qt::blue);
        setPixmap(placeholder);
    }
}

void ItemDrop::createNameTag() {
    m_nameTag = new QGraphicsTextItem(getDropName(), this);
    m_nameTag->setFont(QFont("Arial", 10, QFont::Bold));
    m_nameTag->setDefaultTextColor(Qt::white);
    
    // 设置名称标签位置（在物品上方）
    QRectF itemRect = boundingRect();
    QRectF textRect = m_nameTag->boundingRect();
    m_nameTag->setPos(itemRect.center().x() - textRect.width()/2, itemRect.top() - textRect.height() - 5);
    
    // 初始时隐藏名称标签
    m_nameTag->setVisible(false);
}

QString ItemDrop::getDropName() const {
    switch (m_dropType) {
        case DropType::WeaponKnife:
            return "小刀";
        case DropType::WeaponBall:
            return "实心球";
        case DropType::WeaponRifle:
            return "步枪";
        case DropType::WeaponSniperRifle:
            return "狙击枪";
        case DropType::EquipmentBandage:
            return "绷带";
        case DropType::EquipmentMedkit:
            return "医疗箱";
        case DropType::EquipmentAdrenaline:
            return "肾上腺素";
        case DropType::ArmorHat:
            return "帽子";
        case DropType::ArmorHelmet:
            return "头盔";
        default:
            return "未知物品";
    }
}

QPixmap ItemDrop::getDropIcon() const {
    QPixmap icon(32, 32);
    
    switch (m_dropType) {
        case DropType::WeaponKnife: {
            QString spritePath = ":/Items/Effects/Weapons/Knife/knife.png";
            QPixmap originalIcon = QPixmap(spritePath);
            if (!originalIcon.isNull()) {
                // 缩放到合适大小（约十分之一）
                icon = originalIcon.scaled(32, 32, Qt::KeepAspectRatio, Qt::SmoothTransformation);
            } else {
                icon = QPixmap(32, 32);
                icon.fill(Qt::gray);        // 灰色 - 小刀
            }
            break;
        }
        case DropType::WeaponBall:
            icon.fill(Qt::red);         // 红色 - 实心球
            break;
        case DropType::WeaponRifle: {
            QString spritePath = ":/Items/Effects/Weapons/Rifle/rifle.png";
            QPixmap originalIcon = QPixmap(spritePath);
            if (!originalIcon.isNull()) {
                // 缩放到合适大小（约十分之一）
                icon = originalIcon.scaled(32, 32, Qt::KeepAspectRatio, Qt::SmoothTransformation);
            } else {
                icon = QPixmap(32, 32);
                icon.fill(Qt::darkYellow);  // 深黄色 - 步枪
            }
            break;
        }
        case DropType::WeaponSniperRifle: {
            QString spritePath = ":/Items/Effects/Weapons/Sniper/sniper.png";
            QPixmap originalIcon = QPixmap(spritePath);
            if (!originalIcon.isNull()) {
                // 缩放到合适大小（约十分之一）
                icon = originalIcon.scaled(32, 32, Qt::KeepAspectRatio, Qt::SmoothTransformation);
            } else {
                icon = QPixmap(32, 32);
                icon.fill(Qt::darkRed);     // 深红色 - 狙击枪
            }
            break;
        }
        case DropType::EquipmentBandage: {
            // 使用程序生成的绷带图标
            icon = QPixmap(32, 32);
            icon.fill(Qt::transparent);
            QPainter painter(&icon);
            painter.setRenderHint(QPainter::Antialiasing);
            painter.setBrush(QBrush(Qt::white));
            painter.setPen(QPen(Qt::darkGray, 2));
            painter.drawRoundedRect(4, 8, 24, 16, 4, 4); // 绷带外形
            painter.setBrush(QBrush(Qt::red));
            painter.drawRect(14, 12, 4, 8); // 红十字
            painter.drawRect(10, 14, 12, 4);
            break;
        }
        case DropType::EquipmentMedkit: {
            // 使用程序生成的医疗箱图标
            icon = QPixmap(32, 32);
            icon.fill(Qt::transparent);
            QPainter painter(&icon);
            painter.setRenderHint(QPainter::Antialiasing);
            painter.setBrush(QBrush(Qt::white));
            painter.setPen(QPen(Qt::black, 2));
            painter.drawRect(4, 6, 24, 20); // 医疗箱外形
            painter.setBrush(QBrush(Qt::red));
            painter.drawRect(14, 10, 4, 14); // 红十字
            painter.drawRect(10, 14, 12, 4);
            break;
        }
        case DropType::EquipmentAdrenaline: {
            // 使用程序生成的肾上腺素图标
            icon = QPixmap(32, 32);
            icon.fill(Qt::transparent);
            QPainter painter(&icon);
            painter.setRenderHint(QPainter::Antialiasing);
            painter.setBrush(QBrush(Qt::yellow));
            painter.setPen(QPen(Qt::darkYellow, 2));
            painter.drawEllipse(6, 6, 20, 20); // 圆形容器
            painter.setBrush(QBrush(QColor(255, 165, 0)));  // 橙色
            painter.drawEllipse(10, 10, 12, 12); // 内部液体
            painter.setPen(QPen(Qt::black, 1));
            painter.drawText(QRect(0, 0, 32, 32), Qt::AlignCenter, "A"); // A 字标记
            break;
        }
        case DropType::ArmorHat: {
            // 尝试加载帽子图片
            QPixmap hatIcon = QPixmap(":/Items/Armors/hat.png");
            if (!hatIcon.isNull()) {
                icon = hatIcon.scaled(32, 32, Qt::KeepAspectRatio, Qt::SmoothTransformation);
            } else {
                // 程序生成的帽子图标
                icon = QPixmap(32, 32);
                icon.fill(Qt::transparent);
                QPainter painter(&icon);
                painter.setRenderHint(QPainter::Antialiasing);
                painter.setPen(QPen(Qt::darkBlue, 2));
                painter.setBrush(QColor(100, 100, 200));
                painter.drawEllipse(4, 8, 24, 16); // 帽子主体
                painter.drawRect(2, 20, 28, 4);    // 帽檐
            }
            break;
        }
        case DropType::ArmorHelmet: {
            // 尝试加载头盔图片
            QPixmap helmetIcon = QPixmap(":/Items/Armors/helmet.png");
            if (!helmetIcon.isNull()) {
                icon = helmetIcon.scaled(32, 32, Qt::KeepAspectRatio, Qt::SmoothTransformation);
            } else {
                // 程序生成的头盔图标
                icon = QPixmap(32, 32);
                icon.fill(Qt::transparent);
                QPainter painter(&icon);
                painter.setRenderHint(QPainter::Antialiasing);
                painter.setPen(QPen(Qt::darkGray, 2));
                painter.setBrush(QColor(150, 150, 150));
                painter.drawEllipse(4, 4, 24, 20); // 头盔主体
                painter.setBrush(QColor(80, 80, 80));
                painter.drawRect(8, 12, 16, 4);    // 护目镜
            }
            break;
        }
        default:
            icon.fill(Qt::magenta);     // 品红色 - 未知
            break;
    }
    
    return icon;
}

void ItemDrop::setDropPosition(const QPointF& position) {
    // 从屏幕顶端开始掉落（y = 0），x坐标使用目标位置的x坐标
    m_dropStartPos = QPointF(position.x(), 0);  // 从屏幕顶端开始掉落
    
    // 物品的底部应该对齐平台顶部，所以需要减去物品的高度
    QRectF itemRect = boundingRect();
    m_dropEndPos = QPointF(position.x(), position.y() - itemRect.height());
    
    setPos(m_dropStartPos);
    qDebug() << "设置掉落位置 - 开始:" << m_dropStartPos << "结束:" << m_dropEndPos << "物品高度:" << itemRect.height();
}

void ItemDrop::startDrop() {
    m_isPickable = false;
    m_dropTimer->start();
    qDebug() << "开始掉落物品:" << getDropName();
}

void ItemDrop::updateDropAnimation() {
    // 简单的掉落动画
    QPointF currentPos = pos();
    QPointF targetPos = m_dropEndPos;
    
    if (currentPos.y() < targetPos.y()) {
        // 继续下落
        QPointF newPos = currentPos + QPointF(0, 3.0f);  // 每次下落3像素
        setPos(newPos);
    } else {
        // 到达地面，停止掉落
        setPos(targetPos);
        m_dropTimer->stop();
        m_isPickable = true;
        
        // 显示名称标签
        if (m_nameTag) {
            m_nameTag->setVisible(true);
        }
        
        qDebug() << "物品掉落完成:" << getDropName();
    }
}

bool ItemDrop::canBePickedUp() const {
    return m_isPickable;
}

void ItemDrop::onPickedUp(Character* character) {
    if (!canBePickedUp() || !character) {
        return;
    }
    
    qDebug() << "玩家拾取物品:" << getDropName();
    
    switch (m_dropType) {
        case DropType::WeaponKnife: {
            Knife* knife = new Knife();
            character->setWeapon(knife);
            qDebug() << "装备小刀";
            break;
        }
        case DropType::WeaponBall: {
            Ball* ball = new Ball();
            character->setWeapon(ball);
            qDebug() << "装备实心球";
            break;
        }
        case DropType::WeaponRifle: {
            Rifle* rifle = new Rifle();
            character->setWeapon(rifle);
            qDebug() << "装备步枪";
            break;
        }
        case DropType::WeaponSniperRifle: {
            SniperRifle* sniperRifle = new SniperRifle();
            character->setWeapon(sniperRifle);
            qDebug() << "装备狙击枪";
            break;
        }
        case DropType::EquipmentBandage: {
            // 绷带：立刻恢复25点生命值
            int currentHealth = character->getHealth();
            int maxHealth = character->getMaxHealth();
            int healAmount = qMin(25, maxHealth - currentHealth);
            character->heal(healAmount);
            qDebug() << "使用绷带，恢复" << healAmount << "点生命值";
            break;
        }
        case DropType::EquipmentMedkit: {
            // 医疗箱：立刻恢复全部生命值
            int currentHealth = character->getHealth();
            int maxHealth = character->getMaxHealth();
            int healAmount = maxHealth - currentHealth;
            character->setHealth(maxHealth);
            qDebug() << "使用医疗箱，完全恢复生命值，恢复了" << healAmount << "点";
            break;
        }
        case DropType::EquipmentAdrenaline: {
            // 肾上腺素：15秒加速+持续回血
            character->applySpeedBoost(1.5f, 15000); // 1.5倍速度，持续15秒
            
            // 创建持续回血效果
            QTimer* healTimer = new QTimer();
            healTimer->setInterval(1000); // 每秒触发一次
            
            int remainingTime = 15; // 15秒
            QObject::connect(healTimer, &QTimer::timeout, [character, healTimer, remainingTime]() mutable {
                if (remainingTime <= 0 || !character) {
                    healTimer->deleteLater();
                    return;
                }
                
                // 每秒回血3点
                int currentHealth = character->getHealth();
                int maxHealth = character->getMaxHealth();
                if (currentHealth < maxHealth) {
                    int healAmount = qMin(3, maxHealth - currentHealth);
                    character->heal(healAmount);
                    qDebug() << "肾上腺素回血" << healAmount << "点，剩余" << (remainingTime-1) << "秒";
                }
                
                remainingTime--;
                if (remainingTime <= 0) {
                    healTimer->deleteLater();
                    qDebug() << character->getName() << "肾上腺素效果结束";
                }
            });
            
            healTimer->start();
            qDebug() << "使用肾上腺素，获得15秒加速效果和持续回血";
            break;
        }
        case DropType::ArmorHat: {
            // 帽子护甲
            Hat* hat = new Hat();
            Armor* oldArmor = character->getCurrentArmor();
            if (oldArmor) {
                qDebug() << "玩家已有护甲" << oldArmor->getName() << "，将被替换";
            }
            character->setArmor(hat);
            qDebug() << "装备帽子，免疫拳头伤害，减少小刀伤害";
            break;
        }
        case DropType::ArmorHelmet: {
            // 头盔护甲
            Helmet* helmet = new Helmet();
            Armor* oldArmor = character->getCurrentArmor();
            if (oldArmor) {
                qDebug() << "玩家已有护甲" << oldArmor->getName() << "，将被替换";
            }
            character->setArmor(helmet);
            qDebug() << "装备头盔，吸收70%子弹伤害，耐久度:" << helmet->getDurability();
            break;
        }
        default:
            qDebug() << "未知物品类型";
            break;
    }
    
    // 移除掉落物品
    if (scene()) {
        scene()->removeItem(this);
    }
    // 不要直接delete this，让父对象管理内存
    // delete this;
}
