#ifndef COLLISIONHELPER_H
#define COLLISIONHELPER_H

#include <QRectF>
#include <QVector>

namespace CollisionHelper {
// 检测一个矩形是否与列表中任一障碍物相交
inline bool isColliding(const QRectF& rect, const QVector<QRectF>& obstacles) {
    for (const auto& obs : obstacles) {
        if (rect.intersects(obs))
            return true;
    }
    return false;
}
}

#endif // COLLISIONHELPER_H