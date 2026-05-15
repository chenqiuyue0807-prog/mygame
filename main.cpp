#include <QApplication>
#include <QGraphicsView>
#include "GameEngine.h"

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);

    GameEngine engine;
    QGraphicsView view;
    view.setScene(engine.scene());
    view.setFixedSize(GameConfig::MAP_WIDTH + 10, GameConfig::MAP_HEIGHT + 10);
    view.setWindowTitle("Qt2D 非对称对抗");
    view.show();

    engine.start();
    return a.exec();
}