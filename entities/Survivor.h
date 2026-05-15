#ifndef SURVIVOR_H
#define SURVIVOR_H

#include "Character.h"

class Survivor : public Character {
public:
    Survivor(const QPixmap &pixmap, QGraphicsItem *parent = nullptr);

    int lives() const { return m_lives; }
    bool isHurt() const { return m_lives == 1; }
    bool isDead() const { return m_lives <= 0; }
    bool isBurning() const { return m_burning; }
    void takeDamage();
    void heal();
    void startBurning();
    void updateBurning(float deltaTime);

    virtual void updateLogic(float deltaTime) override;

protected:
    int m_lives = 2;
    bool m_burning = false;
    float m_burnTimer = 0.0f;
};

#endif