#include "GameEngine.h"
#include "GameConfig.h"
#include <QDebug>

GameEngine::GameEngine(QObject *parent) : QObject(parent) {
    m_scene = new GameScene(this);
    connect(&m_loopTimer, &QTimer::timeout, this, &GameEngine::mainLoop);
}

void GameEngine::start() {
    m_loopTimer.start(16); // ~60 FPS
    m_gameState = 1; // 直接进入破译阶段（省略准备阶段）
}

void GameEngine::mainLoop() {
    float deltaTime = 0.016f;
    m_phaseTimer += deltaTime;
    m_scene->advance();

    // 检查密码机全完成
    if (m_gameState == 1) {
        bool allDone = true;
        for (auto *c : m_scene->ciphers()) {
            if (!c->isCompleted()) { allDone = false; break; }
        }
        if (allDone) {
            unlockGates();
            m_gameState = 2;
            m_phaseTimer = 0.0f;
        } else if (m_phaseTimer > 4 * 60) { // 4分钟超时
            m_gameState = 3; // 监管者获胜
            qDebug() << "监管者获胜 - 破译超时";
            return;
        }
    }

    // 逃脱阶段检查
    if (m_gameState == 2) {
        if (m_phaseTimer > GameConfig::ESCAPE_PHASE_TIME) {
            m_gameState = 3; // 监管者获胜
            qDebug() << "监管者获胜 - 逃脱超时";
            return;
        }
        // 检查是否有求生者逃脱（大门全开且玩家碰撞）
        for (auto *gate : m_scene->gates()) {
            if (gate->isOpen() && gate->collidesWithItem(m_scene->player())) {
                m_gameState = 3;
                qDebug() << "求生者获胜！";
                return;
            }
        }
    }
}

void GameEngine::unlockGates() {
    for (auto *gate : m_scene->gates()) {
        gate->unlock();
    }
    qDebug() << "大门已解锁！";
}