#include "Grass.h"
#include <QPainter>

Grass::Grass(QGraphicsItem *parent) : QGraphicsItem(parent) {}

QRectF Grass::boundingRect() const {
    return QRectF(-20, -20, 40, 40);
}

void Grass::paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *) {
    painter->setBrush(QColor(34, 139, 34, 150));
    painter->drawEllipse(-20, -20, 40, 40);
}