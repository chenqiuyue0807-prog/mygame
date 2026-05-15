#include "HunterBehavior.h"
#include "GameConfig.h"
#include <QtMath>
#include "entities/Survivor.h"

HunterBehavior::HunterBehavior(Hunter *hunter, QList<Survivor*> survivors, QList<Wall*> walls)
    : m_hunter(hunter), m_survivors(survivors), m_walls(walls) {}

void HunterBehavior::update(float deltaTime) {
    if (m_hunter->isBreaking()) return;

    // 寻找最近可见求生者（距离<120触发追击）
    Survivor *target = nullptr;
    float minDist = 120.0f;
    for (auto *s : m_survivors) {
        if (s->isDead()) continue;
        QPointF diff = s->pos() - m_hunter->pos();
        float dist = sqrt(diff.x()*diff.x() + diff.y()*diff.y());
        if (dist < minDist) {
            minDist = dist;
            target = s;
        }
    }

    if (target) {
        m_chasing = true;
        m_searchTimer = 0.0f;
        m_lastSeenSurvivor = target->pos();
        m_hunter->setTargetPos(target->pos());
        // 检查是否在攻击范围内
        if (minDist <= GameConfig::HUNTER_ATTACK_RANGE && m_hunter->attackReady()) {
            // 简单朝向判定（忽略角度，简化）
            m_hunter->setAttacking(true);
            m_hunter->resetAttackCooldown();
            // 由场景处理伤害
        }
    } else {
        // 搜索逻辑
        if (m_chasing) {
            m_searchTimer += deltaTime;
            if (m_searchTimer < 4.0f) {
                m_hunter->setTargetPos(m_lastSeenSurvivor);
            } else {
                m_chasing = false;
                m_searchTimer = 0.0f;
            }
        } else {
            // 巡逻密码机
            const auto &ciphers = GameConfig::CIPHER_POSITIONS;
            m_hunter->setTargetPos(ciphers[m_patrolIndex]);
            QPointF diff = ciphers[m_patrolIndex] - m_hunter->pos();
            if (sqrt(diff.x()*diff.x() + diff.y()*diff.y()) < 20.0f) {
                m_patrolIndex = (m_patrolIndex + 1) % ciphers.size();
            }
        }
    }

    // 简单障碍物破坏：如果前方有墙挡住去路
    // 此处省略详细实现，由场景统一碰撞处理
}