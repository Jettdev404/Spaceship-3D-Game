#pragma once
#include <raylib.h>

class Timer {
  public:
    Timer(int duration, bool repeat = false, bool autoStart = false);
    ~Timer();
    void Activate();
    void Deactivate();

  private:
    int duration;
    int startTime;
    bool active;
    bool repeat;
    bool autoStart;
    void Update();
};