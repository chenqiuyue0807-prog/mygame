#ifndef AISURVIVOR_H
#define AISURVIVOR_H

#include "Survivor.h"

class AISurvivor : public Survivor {
public:
    AISurvivor(QGraphicsItem *parent = nullptr);

    void setTargetPos(QPointF pos);
    void setFleeTarget(QPointF pos);
    void updateLogic(float deltaTime) override;

    bool isDecoding() const { return m_decoding; }
    void setDecoding(bool v) { m_decoding = v; }
    QPointF targetPos() const { return m_targetPos; }

private:
    QPointF m_targetPos;
    bool m_decoding = false;
};

#endif