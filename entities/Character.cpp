#include "Character.h"

Character::Character(const QPixmap &pixmap, QGraphicsItem *parent)
    : QGraphicsItem(parent), m_pixmap(pixmap), m_speed(0)
{
    setFlag(QGraphicsItem::ItemIsFocusable, true);
    m_dir = QPointF(1, 0); // 默认右侧
}

void Character::setDirection(int dx, int dy) {
    if (dx != 0 || dy != 0) {
        m_dir = QPointF(dx, dy);
        float len = sqrt(m_dir.x()*m_dir.x() + m_dir.y()*m_dir.y());
        m_dir /= len;
    }
}

QRectF Character::boundingRect() const {
    return QRectF(-16, -16, 32, 32);
}

void Character::paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *) {
    painter->drawPixmap(-16, -16, 32, 32, m_pixmap);
}