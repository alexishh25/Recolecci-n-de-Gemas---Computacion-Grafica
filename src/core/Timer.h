#ifndef TIMER_H
#define TIMER_H

class Timer {
private:
    float deltaTime;
    float totalTime;
    // En la implementación real se pueden usar variables de tipo std::chrono para medir el tiempo real.

public:
    Timer();
    ~Timer();

    void reset();
    void update();

    float getDeltaTime() const;
    float getTotalTime() const;
};

#endif // TIMER_H
