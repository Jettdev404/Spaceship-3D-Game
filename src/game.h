#pragma once
#include <raylib.h>
#include "spaceship.h"

class Game {
  public:
    Game();
    ~Game();
    void Draw();
    void Update();
    void HandleInput();
    void HandleScore();

  private:
    Spaceship spaceship;
};