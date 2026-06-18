#pragma once
#include <raylib.h>
#include <functional>

class Timer {
  public:
    Timer();
    Timer(int duration, std::function<void()> callback, bool repeat = false, bool autoStart = false);
    ~Timer();
    void Activate();
    void Update();

  private:
    int duration;
    int startTime;
    bool autoStart;
    bool active;
    bool repeat;
    void Deactivate();
    std::function<void()> callback; 
};