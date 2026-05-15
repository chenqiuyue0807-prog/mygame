#ifndef PLAYERSURVIVOR_H
#define PLAYERSURVIVOR_H

#include "Survivor.h"
#include <QKeyEvent>

class PlayerSurvivor : public Survivor {
public:
    PlayerSurvivor(QGraphicsItem *parent = nullptr);

    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;

    void setMoveUp(bool v) { m_up = v; }
    void setMoveDown(bool v) { m_down = v; }
    void setMoveLeft(bool v) { m_left = v; }
    void setMoveRight(bool v) { m_right = v; }
    bool isInteracting() const { return m_interact; }
    void setInteract(bool v) { m_interact = v; }
    bool isUsingSkill() const { return m_useSkill; }
    void setUseSkill(bool v) { m_useSkill = v; }

    void updateLogic(float deltaTime) override;

private:
    bool m_up = false, m_down = false, m_left = false, m_right = false;
    bool m_interact = false;
    bool m_useSkill = false;
};

#endif