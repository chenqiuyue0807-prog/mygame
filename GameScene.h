#ifndef GAMESCENE_H
#define GAMESCENE_H

#include <QGraphicsScene>
#include "entities/PlayerSurvivor.h"
#include "entities/AISurvivor.h"
#include "entities/Hunter.h"
#include "entities/CipherMachine.h"
#include "entities/Gate.h"
#include "entities/Wall.h"
#include "entities/Grass.h"

class GameEngine;

class GameScene : public QGraphicsScene {
    Q_OBJECT
public:
    GameScene(GameEngine *engine, QObject *parent = nullptr);

    void setupMap();
    void updateAIBehaviors();
    void advance() override;  // 每帧逻辑更新

    Hunter *hunter() const { return m_hunter; }
    PlayerSurvivor *player() const { return m_player; }
    QList<CipherMachine*> ciphers() const { return m_ciphers; }
    QList<Gate*> gates() const { return m_gates; }

    void handlePlayerInteract();
    void handlePlayerSkill();

protected:
    void keyPressEvent(QKeyEvent *event) override;
    void keyReleaseEvent(QKeyEvent *event) override;

private:
    GameEngine *m_engine;
    PlayerSurvivor *m_player;
    AISurvivor *m_aiSurv1, *m_aiSurv2;
    Hunter *m_hunter;
    QList<CipherMachine*> m_ciphers;
    QList<Gate*> m_gates;
    QList<Wall*> m_walls;
    QList<Grass*> m_grasses;

    void checkCollisions();
    void checkCipherInteraction(Survivor *survivor);
    void checkGateInteraction(Survivor *survivor);
    void updateGrassOpacity();
    void handleHunterAttack();
};

#endif