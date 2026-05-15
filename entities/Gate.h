#ifndef GATE_H
#define GATE_H

#include <QGraphicsItem>

class Gate : public QGraphicsItem {
public:
    Gate(QGraphicsItem *parent = nullptr);

    bool isUnlocked() const { return m_unlocked; }
    void unlock();
    float openProgress() const { return m_openProgress; }
    void addOpenProgress(float amount);
    bool isOpen() const { return m_openProgress >= 1.0f; }

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

private:
    bool m_unlocked = false;
    float m_openProgress = 0.0f;
};

#endif