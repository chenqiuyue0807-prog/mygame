#ifndef CHARACTER_H
#define CHARACTER_H

#include <QGraphicsItem>
#include <QPainter>

class Character : public QGraphicsItem {
public:
    Character(const QPixmap &pixmap, QGraphicsItem *parent = nullptr);

    void setSpeed(float speed) { m_speed = speed; }
    float speed() const { return m_speed; }

    void setDirection(int dx, int dy);   // 设置朝向（用于攻击扇形）
    QPointF direction() const { return m_dir; }

    virtual void updateLogic(float deltaTime) = 0;

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

protected:
    QPixmap m_pixmap;
    float m_speed;
    QPointF m_dir;    // 单位向量朝向
};

#endif