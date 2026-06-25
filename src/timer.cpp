#include "timer.h"

Timer::Timer() {

}

Timer::Timer(float duration, std::function<void()> callback, bool repeat, bool autoStart) {
  this->duration = duration;
  startTime = 0;
  active = false;
  this->repeat = repeat;
  this->autoStart = autoStart;
  this->callback = callback;

  if (autoStart) {
    Activate();
  }
}

Timer::~Timer() {

}

void Timer::Activate() {
  active = true;
  startTime = GetTime();
}

void Timer::Deactivate() {
  active = false;
  startTime = 0;
  if (repeat) {
    Activate();
  }
}

void Timer::Update() {
  if (active) {
    if (GetTime() - startTime >= duration) {
      callback();
      Deactivate();
    }
  }
}