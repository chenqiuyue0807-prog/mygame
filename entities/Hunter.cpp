#include "Hunter.h"
#include "GameConfig.h"

Hunter::Hunter(QGraphicsItem *parent)
    : Character(QPixmap(":/hunter.png"), parent)
{
    setSpeed(GameConfig::HUNTER_SPEED);
}

void Hunter::setTargetPos(QPointF pos) {
    m_targetPos = pos;
}

bool Hunter::attackReady() const {
    return m_attackCooldown <= 0.0f;
}

void Hunter::resetAttackCooldown() {
    m_attackCooldown = GameConfig::HUNTER_ATTACK_COOLDOWN;
}

void Hunter::updateCooldown(float deltaTime) {
    if (m_attackCooldown > 0.0f)
        m_attackCooldown -= deltaTime;
}

void Hunter::startBreak(float time) {
    m_breaking = true;
    m_breakTimer = time;
    m_speed = 0; // 破坏时不动
}

void Hunter::stopBreak() {
    m_breaking = false;
    m_speed = GameConfig::HUNTER_SPEED;
}

void Hunter::updateBreak(float deltaTime) {
    if (m_breaking) {
        m_breakTimer -= deltaTime;
        if (m_breakTimer <= 0.0f) {
            stopBreak();
            // 通知场景破坏完成（由场景处理）
        }
    }
}

void Hunter::updateLogic(float deltaTime) {
    updateCooldown(deltaTime);
    updateBreak(deltaTime);
    if (!m_breaking && !isAttacking()) {
        QPointF dir = m_targetPos - pos();
        float dist = sqrt(dir.x()*dir.x() + dir.y()*dir.y());
        if (dist > 5.0f) {
            dir /= dist;
            setDirection(dir.x(), dir.y());
            QPointF newPos = pos() + dir * speed() * deltaTime;
            setPos(newPos);
        }
    }
}