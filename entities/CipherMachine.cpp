#include "CipherMachine.h"
#include <QPainter>

CipherMachine::CipherMachine(QGraphicsItem *parent) : QGraphicsItem(parent) {
}

void CipherMachine::addProgress(float amount) {
    if (!isCompleted()) {
        m_progress += amount;
        if (m_progress > 1.0f) m_progress = 1.0f;
        update();
    }
}

QRectF CipherMachine::boundingRect() const {
    return QRectF(-20, -20, 40, 40);
}

void CipherMachine::paint(QPainter *painter, const QStyleOptionGraphicsItem *, QWidget *) {
    painter->setBrush(isCompleted() ? Qt::green : Qt::gray);
    painter->drawEllipse(-20, -20, 40, 40);
    painter->drawText(-10, 5, QString::number(int(m_progress*100)) + "%");
}