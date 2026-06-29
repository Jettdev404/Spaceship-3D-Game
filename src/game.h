#pragma once
#include <raylib.h>
#include <vector>
#include "spaceship.h"
#include "models.h"
#include "timer.h"

class Game {
  public:
    Game();
    ~Game();
    void Draw();
    void Update();
    void HandleInput();
    void DrawScore();
    void GameOver();
    float GetRandomFloat(float min, float max);
    bool gameOver;

  private:
    Spaceship spaceship;
    std::vector<Models> meteors;
    Timer meteorTimer;
    Timer meteorDeathTimer;
    Shader flashShader;
    int shaderLocation;
    int score;
    void SpawnMeteors();
    void CheckCollisions();
    void DestroyMeteor();
};