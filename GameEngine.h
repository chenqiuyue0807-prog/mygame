#ifndef GAMEENGINE_H
#define GAMEENGINE_H

#include <QObject>
#include <QTimer>
#include "GameScene.h"

class GameEngine : public QObject {
    Q_OBJECT
public:
    GameEngine(QObject *parent = nullptr);
    void start();

    int gameState() const { return m_gameState; } // 0:准备,1:破译,2:逃脱,3:结算
    float phaseTimer() const { return m_phaseTimer; }

private slots:
    void mainLoop();

private:
    QTimer m_loopTimer;
    GameScene *m_scene;
    int m_gameState = 0;
    float m_phaseTimer = 0.0f;

    void checkPhaseCompletion();
    void unlockGates();
};

#endif