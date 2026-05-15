#ifndef GAMEUI_H
#define GAMEUI_H

#include <QWidget>
#include <QLabel>
#include <QProgressBar>

class GameUI : public QWidget {
    Q_OBJECT
public:
    explicit GameUI(QWidget *parent = nullptr);

    void showGameUI();                  // 游戏进行时的界面
    void showResult(bool survivorWin);  // 结算界面
    void updateProgress(int decodedCount, int total);

private:
    QLabel* m_statusLabel;
    QProgressBar* m_progressBar;
    QLabel* m_resultLabel;
};

#endif // GAMEUI_H