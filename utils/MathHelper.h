#ifndef MATHHELPER_H
#define MATHHELPER_H

#include <QPointF>
#include <cmath>

namespace MathHelper {
inline double distance(const QPointF& p1, const QPointF& p2) {
    double dx = p2.x() - p1.x();
    double dy = p2.y() - p1.y();
    return std::sqrt(dx * dx + dy * dy);
}

// 暂未用到的扇形角度判断，后续版本需要
// inline bool isInSector(...) { ... }
}

#endif // MATHHELPER_H