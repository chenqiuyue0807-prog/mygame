#include "PlayerSurvivor.h"

PlayerSurvivor::PlayerSurvivor(QGraphicsItem *parent)
    : Survivor(QPixmap(":/survivor.png"), parent) // 替换为你的资源
{
    setSpeed(GameConfig::SURVIVOR_SPEED);
    setFlag(QGraphicsItem::ItemIsFocusable, true);
}

void PlayerSurvivor::keyPressEvent(QKeyEvent *event) {
    switch (event->key()) {
    case Qt::Key_W: m_up = true; break;
    case Qt::Key_S: m_down = true; break;
    case Qt::Key_A: m_left = true; break;
    case Qt::Key_D: m_right = true; break;
    case Qt::Key_Space: m_interact = true; break;
    case Qt::Key_F: m_useSkill = true; break;
    default: break;
    }
}

void PlayerSurvivor::keyReleaseEvent(QKeyEvent *event) {
    switch (event->key()) {
    case Qt::Key_W: m_up = false; break;
    case Qt::Key_S: m_down = false; break;
    case Qt::Key_A: m_left = false; break;
    case Qt::Key_D: m_right = false; break;
    case Qt::Key_Space: m_interact = false; break;
    case Qt::Key_F: m_useSkill = false; break;
    default: break;
    }
}

void PlayerSurvivor::updateLogic(float deltaTime) {
    if (!isDead() && !m_burning) {
        int dx = (m_right - m_left);
        int dy = (m_down - m_up);
        if (dx != 0 || dy != 0) {
            setDirection(dx, dy);
            QPointF newPos = pos() + QPointF(dx, dy) * speed() * deltaTime;
            setPos(newPos);
        }
    }
    Survivor::updateLogic(deltaTime);
}