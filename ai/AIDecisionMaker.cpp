#include "AIDecisionMaker.h"
#include "GameScene.h"

AIDecisionMaker::AIDecisionMaker(GameScene *scene) : m_scene(scene) {
    connect(&m_timer, &QTimer::timeout, this, &AIDecisionMaker::decide);
}

void AIDecisionMaker::start() {
    m_timer.start(int(GameConfig::AI_DECISION_INTERVAL * 1000));
}

void AIDecisionMaker::stop() {
    m_timer.stop();
}

void AIDecisionMaker::decide() {
    m_scene->updateAIBehaviors();
}