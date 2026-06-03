#include "Timer.h"

Timer::Timer() : deltaTime(0.0f), totalTime(0.0f) {
    reset();
}

Timer::~Timer() {
}

void Timer::reset() {
    deltaTime = 0.0f;
    totalTime = 0.0f;
}

void Timer::update() {
    // Aquí se calcularía la diferencia de tiempo entre fotogramas (deltaTime)
    // y se acumularía en totalTime.
}

float Timer::getDeltaTime() const {
    return deltaTime;
}

float Timer::getTotalTime() const {
    return totalTime;
}
