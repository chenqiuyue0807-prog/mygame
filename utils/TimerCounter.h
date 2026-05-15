#ifndef TIMERCOUNTER_H
#define TIMERCOUNTER_H

// 统一的帧计数器，替代多个 QTimer
class TimerCounter {
public:
    TimerCounter() : m_frameCount(0) {}

    void tick() { m_frameCount++; }
    int getFrameCount() const { return m_frameCount; }
    void reset() { m_frameCount = 0; }

private:
    int m_frameCount;
};

#endif // TIMERCOUNTER_H