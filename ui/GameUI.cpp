#include "GameUI.h"
#include <QVBoxLayout>

GameUI::GameUI(QWidget *parent) : QWidget(parent) {
    auto* layout = new QVBoxLayout(this);
    m_statusLabel = new QLabel("破译进度");
    m_progressBar = new QProgressBar();
    m_progressBar->setRange(0, 3);
    m_resultLabel = new QLabel();
    m_resultLabel->setAlignment(Qt::AlignCenter);
    m_resultLabel->setStyleSheet("font-size: 24px; font-weight: bold; color: white;");
    m_resultLabel->hide();

    layout->addWidget(m_statusLabel);
    layout->addWidget(m_progressBar);
    layout->addStretch();
    layout->addWidget(m_resultLabel);
    setLayout(layout);
}

void GameUI::showGameUI() {
    m_statusLabel->show();
    m_progressBar->show();
    m_resultLabel->hide();
}

void GameUI::showResult(bool survivorWin) {
    m_statusLabel->hide();
    m_progressBar->hide();
    m_resultLabel->show();
    if (survivorWin)
        m_resultLabel->setText("求生者获胜！");
    else
        m_resultLabel->setText("监管者获胜...");
}

void GameUI::updateProgress(int decodedCount, int total) {
    m_progressBar->setValue(decodedCount);
    m_statusLabel->setText(QString("破译进度: %1 / %2").arg(decodedCount).arg(total));
}