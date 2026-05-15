#include "AISurvivor.h"
#include <QtMath>

AISurvivor::AISurvivor(QGraphicsItem *parent)
    : Survivor(QPixmap(":/ai_survivor.png"), parent)
{
    setSpeed(GameConfig::SURVIVOR_SPEED);
}

void AISurvivor::setTargetPos(QPointF pos) {
    m_targetPos = pos;
}

void AISurvivor::setFleeTarget(QPointF pos) {
    // 逃跑方向：远离目标点
    QPointF dir = pos - this->pos();
    float len = sqrt(dir.x()*dir.x() + dir.y()*dir.y());
    if (len > 0) {
        dir /= len;
        m_targetPos = this->pos() - dir * 100.0f; // 跑100像素
    }
}

void AISurvivor::updateLogic(float deltaTime) {
    if (!isDead() && !m_burning) {
        QPointF dir = m_targetPos - pos();
        float dist = sqrt(dir.x()*dir.x() + dir.y()*dir.y());
        if (dist > 5.0f) {
            dir /= dist;
            setDirection(dir.x(), dir.y());
            QPointF newPos = pos() + dir * speed() * deltaTime;
            setPos(newPos);
        }
    }
    Survivor::updateLogic(deltaTime);
}