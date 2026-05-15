#include "ai/SurvivorBehavior.h"
#include "GameConfig.h"
#include <QtMath>
#include "entities/CipherMachine.h"

SurvivorBehavior::SurvivorBehavior(QList<AISurvivor*> survivors,
                                   QList<CipherMachine*> ciphers, Hunter *hunter)
    : m_survivors(survivors), m_ciphers(ciphers), m_hunter(hunter) {}

void SurvivorBehavior::update(float deltaTime) {
    for (auto *surv : m_survivors) {
        if (surv->isDead()) continue;
        // 如果监管者离自己很近（<200），逃跑至最近草丛或远离
        QPointF hunterDiff = m_hunter->pos() - surv->pos();
        float distToHunter = sqrt(hunterDiff.x()*hunterDiff.x() + hunterDiff.y()*hunterDiff.y());
        if (distToHunter < 200.0f) {
            surv->setFleeTarget(m_hunter->pos());
            surv->setDecoding(false);
        } else {
            // 前往未完成的密码机
            CipherMachine *targetCipher = nullptr;
            float minDist = 10000.0f;
            for (auto *c : m_ciphers) {
                if (c->isCompleted()) continue;
                float d = sqrt((c->pos()-surv->pos()).x()*(c->pos()-surv->pos()).x() +
                               (c->pos()-surv->pos()).y()*(c->pos()-surv->pos()).y());
                if (d < minDist) {
                    minDist = d;
                    targetCipher = c;
                }
            }
            if (targetCipher) {
                surv->setTargetPos(targetCipher->pos());
                // 进入破译范围自动设为破译状态（由场景处理）
            }
        }
    }
}