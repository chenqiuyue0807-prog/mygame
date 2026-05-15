#ifndef HUNTER_H
#define HUNTER_H

#include "Character.h"

class Hunter : public Character {
public:
    Hunter(QGraphicsItem *parent = nullptr);

    void setTargetPos(QPointF pos);
    bool attackReady() const;
    void resetAttackCooldown();
    void updateCooldown(float deltaTime);

    void updateLogic(float deltaTime) override;

    bool isAttacking() const { return m_attacking; }
    void setAttacking(bool v) { m_attacking = v; }
    bool isBreaking() const { return m_breaking; }
    void startBreak(float time);
    void stopBreak();
    void updateBreak(float deltaTime);

private:
    QPointF m_targetPos;
    float m_attackCooldown = 0.0f;
    bool m_attacking = false;
    bool m_breaking = false;
    float m_breakTimer = 0.0f;
};

#endif