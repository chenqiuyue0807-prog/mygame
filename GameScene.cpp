#include "GameScene.h"
#include "GameEngine.h"
#include "GameConfig.h"
#include <QKeyEvent>
#include <QTimer>
#include <QtMath>

GameScene::GameScene(GameEngine *engine, QObject *parent)
    : QGraphicsScene(0, 0, GameConfig::MAP_WIDTH, GameConfig::MAP_HEIGHT, parent),
    m_engine(engine)
{
    setupMap();
    // 60 FPS 定时器在 GameEngine 中驱动
}

void GameScene::setupMap() {
    // 障碍物
    for (auto &obs : GameConfig::obstacleLayout()) {
        auto *wall = new Wall(obs.second);
        wall->setPos(obs.first);
        addItem(wall);
        m_walls.append(wall);
    }
    // 草丛
    for (auto &g : GameConfig::grassLayout()) {
        auto *grass = new Grass();
        grass->setPos(g);
        addItem(grass);
        m_grasses.append(grass);
    }
    // 密码机
    for (auto &pos : GameConfig::CIPHER_POSITIONS) {
        auto *cipher = new CipherMachine();
        cipher->setPos(pos);
        addItem(cipher);
        m_ciphers.append(cipher);
    }
    // 大门
    for (auto &pos : GameConfig::GATE_POSITIONS) {
        auto *gate = new Gate();
        gate->setPos(pos);
        addItem(gate);
        m_gates.append(gate);
    }
    // 监管者
    m_hunter = new Hunter();
    m_hunter->setPos(GameConfig::HUNTER_SPAWN);
    addItem(m_hunter);
    // 玩家
    m_player = new PlayerSurvivor();
    m_player->setPos(GameConfig::SURVIVOR_SPAWNS[0]);
    addItem(m_player);
    m_player->setFocus();
    // AI 求生者
    m_aiSurv1 = new AISurvivor();
    m_aiSurv1->setPos(GameConfig::SURVIVOR_SPAWNS[1]);
    addItem(m_aiSurv1);
    m_aiSurv2 = new AISurvivor();
    m_aiSurv2->setPos(GameConfig::SURVIVOR_SPAWNS[2]);
    addItem(m_aiSurv2);
}

void GameScene::advance() {
    float deltaTime = 1.0f / 60.0f; // 假设60FPS
    m_player->updateLogic(deltaTime);
    m_aiSurv1->updateLogic(deltaTime);
    m_aiSurv2->updateLogic(deltaTime);
    m_hunter->updateLogic(deltaTime);

    checkCollisions();
    updateGrassOpacity();
    handleHunterAttack();

    // 检查交互按钮
    // 玩家交互通过键盘事件触发
}

void GameScene::updateAIBehaviors() {
    // 这里调用 Behaviors 更新目标
    // 为简化，直接在 advance 中调用 Behavior 的 update
    // 或者将 Behavior 作为场景成员
    // 简单实现：直接在这里写简单决策
    QList<Survivor*> survivors;
    survivors << m_player << m_aiSurv1 << m_aiSurv2;
    // 监管者行为
    // ... 省略详细，可参考 HunterBehavior 实现
    // AI 求生者行为
    // ...
}

void GameScene::keyPressEvent(QKeyEvent *event) {
    if (event->key() == Qt::Key_Space) {
        handlePlayerInteract();
    } else if (event->key() == Qt::Key_F) {
        handlePlayerSkill();
    }
    QGraphicsScene::keyPressEvent(event);
}

void GameScene::keyReleaseEvent(QKeyEvent *event) {
    QGraphicsScene::keyReleaseEvent(event);
}

void GameScene::handlePlayerInteract() {
    Survivor *s = m_player;
    // 密码机交互
    for (auto *cipher : m_ciphers) {
        if (cipher->isCompleted()) continue;
        QPointF diff = cipher->pos() - s->pos();
        if (sqrt(diff.x()*diff.x() + diff.y()*diff.y()) <= GameConfig::INTERACT_DIST) {
            cipher->addProgress(0.02f); // 每帧增加一点，实际需要计时
            break;
        }
    }
    // 大门交互
    for (auto *gate : m_gates) {
        if (!gate->isUnlocked() || gate->isOpen()) continue;
        QPointF diff = gate->pos() - s->pos();
        if (sqrt(diff.x()*diff.x() + diff.y()*diff.y()) <= GameConfig::INTERACT_DIST) {
            gate->addOpenProgress(0.02f);
            break;
        }
    }
}

void GameScene::handlePlayerSkill() {
    // 简单治疗：如果是医生角色
    m_player->heal();
}

void GameScene::checkCollisions() {
    // 角色与墙壁碰撞回退（简单实现）
    for (auto *wall : m_walls) {
        if (wall->isDestroyed()) continue;
        if (m_player->collidesWithItem(wall)) {
            m_player->setPos(m_player->pos() - (m_player->direction() * 2.0f));
        }
        // AI 同样处理...
    }
}

void GameScene::updateGrassOpacity() {
    // 求生者进入草丛半透明
    for (auto *grass : m_grasses) {
        bool playerIn = grass->collidesWithItem(m_player);
        m_player->setOpacity(playerIn ? GameConfig::GRASS_OPACITY : 1.0);
        // AI 求生者也类似
    }
}

void GameScene::handleHunterAttack() {
    if (!m_hunter->isAttacking()) return;
    // 扇形攻击范围内所有求生者受伤
    float range = GameConfig::HUNTER_ATTACK_RANGE;
    float halfAngle = GameConfig::HUNTER_ATTACK_ANGLE * M_PI / 180.0;
    QList<Survivor*> survivors;
    survivors << m_player << m_aiSurv1 << m_aiSurv2;
    for (auto *s : survivors) {
        if (s->isDead()) continue;
        QPointF diff = s->pos() - m_hunter->pos();
        float dist = sqrt(diff.x()*diff.x() + diff.y()*diff.y());
        if (dist > range) continue;
        // 角度判断
        float angle = acos((diff.x()*m_hunter->direction().x() + diff.y()*m_hunter->direction().y()) / dist);
        if (angle <= halfAngle) {
            // 射线检测（简单：检查连线是否穿过任何未破坏墙壁）
            bool blocked = false;
            for (auto *wall : m_walls) {
                if (wall->isDestroyed()) continue;
                // 简单包围盒检测
                if (wall->collidesWithItem(m_hunter) || wall->collidesWithItem(s)) continue; // 已在内部
                // 点到线段距离简化判断
                // ...
            }
            if (!blocked) {
                s->takeDamage();
            }
        }
    }
    m_hunter->setAttacking(false);
}