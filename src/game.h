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
    void DrawGameOver();
    float GetRandomFloat(float min, float max);
    Music music;

  private:
    Spaceship spaceship;
    std::vector<Models> meteors;
    Timer meteorTimer;
    Timer meteorDeathTimer;
    Shader flashShader;
    int shaderLocation;
    int score;
    bool isGameOver;
    Sound explosionSound;
    Sound gameOverSound;
    void SpawnMeteors();
    void CheckCollisions();
    void DestroyMeteor();
    void Reset();
};