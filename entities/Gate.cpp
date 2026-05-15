#include "Gate.h"
#include <QPainter>

Gate::Gate(QGraphicsItem *parent) : QGraphicsItem(parent) {
    setVisible(false);
}

void Gate::unlock() {
    m_unlocked = true;
    setVisible(true);
}

void Gate::addOpenProgress(float amount) {
    if (m_unlocked && !isOpen()) {
        m_openProgress += amount;
        if (m_openProgress > 1.0f) m_openProgress = 1.0f;
        update();
    }
}

QRectF Gate::boundingRect() const {
    return QRectF(-25, -25, 50, 50);
}

void Gate::paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *) {
    painter->setBrush(isOpen() ? Qt::yellow : (m_unlocked ? Qt::blue : Qt::darkGray));
    painter->drawRect(-25, -25, 50, 50);
    if (m_unlocked)
        painter->drawText(-15, 5, QString::number(int(m_openProgress*100)) + "%");
}