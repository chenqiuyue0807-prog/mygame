#include "Survivor.h"
#include "GameConfig.h"
#include <QDebug>

Survivor::Survivor(const QPixmap &pixmap, QGraphicsItem *parent)
    : Character(pixmap, parent)
{
}

void Survivor::takeDamage() {
    if (m_lives > 0) {
        m_lives--;
        if (m_lives == 1) {
            // 受伤减速
            setSpeed(speed() * GameConfig::HURT_SPEED_MULT);
        } else if (m_lives == 0) {
            startBurning();
        }
    }
}

void Survivor::heal() {
    if (m_lives == 1) {
        m_lives = 2;
        setSpeed(GameConfig::SURVIVOR_SPEED);
    }
}

void Survivor::startBurning() {
    m_burning = true;
    m_burnTimer = GameConfig::BURN_TIME;
}

void Survivor::updateBurning(float deltaTime) {
    if (m_burning) {
        m_burnTimer -= deltaTime;
        if (m_burnTimer <= 0) {
            m_burning = false;
            m_lives = 0; // 正式淘汰
            setVisible(false);
            setEnabled(false);
        }
    }
}

void Survivor::updateLogic(float deltaTime) {
    updateBurning(deltaTime);
}