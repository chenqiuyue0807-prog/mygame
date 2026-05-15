#include "Wall.h"
#include <QPainter>

Wall::Wall(GameConfig::ObstacleType type, QGraphicsItem *parent)
    : QGraphicsItem(parent), m_type(type) {}

void Wall::destroy() {
    m_destroyed = true;
    setVisible(false);
    setEnabled(false);
}

QRectF Wall::boundingRect() const {
    return QRectF(-15, -15, 30, 30);
}

void Wall::paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *) {
    painter->setBrush(m_type == GameConfig::WALL ? Qt::darkRed :
                          m_type == GameConfig::BOX ? Qt::darkYellow : Qt::darkCyan);
    painter->drawRect(-15, -15, 30, 30);
}