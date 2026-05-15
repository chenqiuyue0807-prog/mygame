#ifndef GAMECONFIG_H
#define GAMECONFIG_H

#include <QPointF>
#include <vector>

namespace GameConfig {
// 地图大小
constexpr int MAP_WIDTH = 1200;
constexpr int MAP_HEIGHT = 800;

// 移动速度（像素/秒）
constexpr float SURVIVOR_SPEED = 120.0f;
constexpr float HUNTER_SPEED = 140.0f;
constexpr float HURT_SPEED_MULT = 0.8f;

// 攻击
constexpr float HUNTER_ATTACK_RANGE = 60.0f;
constexpr float HUNTER_ATTACK_ANGLE = 45.0f;   // 扇形半角
constexpr int   HUNTER_ATTACK_COOLDOWN = 8;     // 秒

// 交互距离
constexpr float INTERACT_DIST = 30.0f;

// 破译
constexpr int   CIPHER_DECODE_TIME = 45;        // 秒（单台）
constexpr float DECODE_FAIL_CHANCE = 0.2f;      // 每5秒失败概率
constexpr float DECODE_FAIL_REDUCE = 0.05f;     // 失败倒退进度比

// 大门
constexpr int   GATE_OPEN_TIME = 10;            // 秒
constexpr int   ESCAPE_PHASE_TIME = 60;         // 逃脱阶段限时

// 监管者破坏障碍物时间（秒）
constexpr float WALL_BREAK_TIME = 3.0f;
constexpr float BOX_BREAK_TIME = 2.0f;
constexpr float PALLET_BREAK_TIME = 1.0f;

// 草丛
constexpr float GRASS_DETECT_RANGE = 50.0f;     // 草丛晃动距离
constexpr float GRASS_OPACITY = 0.5f;           // 求生者半透明度

// AI决策间隔
constexpr float AI_DECISION_INTERVAL = 0.2f;    // 秒

// 燃烧/救助
constexpr float BURN_TIME = 30.0f;              // 秒
constexpr float RESCUE_TIME = 2.0f;             // 秒

// 障碍物类型
enum ObstacleType { WALL, BOX, PALLET };

// 预定义地图坐标（部分关键点）
const std::vector<QPointF> CIPHER_POSITIONS = {
    {200, 200}, {600, 400}, {1000, 600}
};
const std::vector<QPointF> GATE_POSITIONS = {
    {100, 400}, {1100, 400}
};
const QPointF HUNTER_SPAWN = {600, 400};
const std::vector<QPointF> SURVIVOR_SPAWNS = {
    {150, 150}, {1050, 150}, {600, 700}   // 玩家和两个AI
};

// 障碍物列表（手动放置）
inline std::vector<std::pair<QPointF, ObstacleType>> obstacleLayout() {
    return {
        {{300, 300}, WALL}, {{300, 320}, WALL}, {{300, 340}, WALL},
        {{800, 500}, BOX}, {{810, 500}, BOX},
        {{500, 200}, PALLET}
    };
}

// 草丛列表
inline std::vector<QPointF> grassLayout() {
    return {
        {400, 500}, {420, 500}, {440, 500},
        {700, 300}, {700, 320}
    };
}
}

#endif // GAMECONFIG_H