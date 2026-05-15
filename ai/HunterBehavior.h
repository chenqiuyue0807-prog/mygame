#ifndef HUNTERBEHAVIOR_H
#define HUNTERBEHAVIOR_H

#include "entities/Hunter.h"
#include <QList>

class Survivor;
class Wall;

class HunterBehavior {
public:
    HunterBehavior(Hunter *hunter, QList<Survivor*> survivors, QList<Wall*> walls);
    void update(float deltaTime);

private:
    Hunter *m_hunter;
    QList<Survivor*> m_survivors;
    QList<Wall*> m_walls;
    int m_patrolIndex = 0;
    QPointF m_lastSeenSurvivor;
    float m_searchTimer = 0.0f;
    bool m_chasing = false;
};

#endif