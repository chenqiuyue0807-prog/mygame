#ifndef WALL_H
#define WALL_H

#include <QGraphicsItem>
#include "GameConfig.h"

class Wall : public QGraphicsItem {
public:
    Wall(GameConfig::ObstacleType type, QGraphicsItem *parent = nullptr);
    GameConfig::ObstacleType obstacleType() const { return m_type; }
    bool isDestroyed() const { return m_destroyed; }
    void destroy();

    QRectF boundingRect() const override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

    float breakTime() const {
        switch (m_type) {
        case GameConfig::WALL: return GameConfig::WALL_BREAK_TIME;
        case GameConfig::BOX: return GameConfig::BOX_BREAK_TIME;
        case GameConfig::PALLET: return GameConfig::PALLET_BREAK_TIME;
        }
        return 1.0f;
    }

private:
    GameConfig::ObstacleType m_type;
    bool m_destroyed = false;
};

#endif