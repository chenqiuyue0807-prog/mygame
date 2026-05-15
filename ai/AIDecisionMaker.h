#ifndef AIDECISIONMAKER_H
#define AIDECISIONMAKER_H

#include <QObject>
#include <QTimer>

class GameScene;

class AIDecisionMaker : public QObject {
    Q_OBJECT
public:
    AIDecisionMaker(GameScene *scene);
    void start();
    void stop();

private slots:
    void decide();

private:
    QTimer m_timer;
    GameScene *m_scene;
};

#endif