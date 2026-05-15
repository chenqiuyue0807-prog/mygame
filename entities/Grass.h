#ifndef GRASS_H
#define GRASS_H

#include <QGraphicsItem>

class Grass : public QGraphicsItem {
public:
    Grass(QGraphicsItem *parent = nullptr);
    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;
};

#endif