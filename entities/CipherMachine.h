#ifndef CIPHERMACHINE_H
#define CIPHERMACHINE_H

#include <QGraphicsItem>

class CipherMachine : public QGraphicsItem {
public:
    CipherMachine(QGraphicsItem *parent = nullptr);

    float progress() const { return m_progress; }
    void addProgress(float amount);
    bool isCompleted() const { return m_progress >= 1.0f; }

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

private:
    float m_progress = 0.0f;
};

#endif