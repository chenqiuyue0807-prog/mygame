#ifndef SURVIVORBEHAVIOR_H
#define SURVIVORBEHAVIOR_H

#include <QList>
#include "entities/AISurvivor.h"

class CipherMachine;
class Hunter;

class SurvivorBehavior {
public:
    SurvivorBehavior(QList<AISurvivor*> survivors, QList<CipherMachine*> ciphers, Hunter *hunter);
    void update(float deltaTime);

private:
    QList<AISurvivor*> m_survivors;
    QList<CipherMachine*> m_ciphers;
    Hunter *m_hunter;
};

#endif