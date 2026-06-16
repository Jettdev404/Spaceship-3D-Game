#pragma once
#include <raylib.h>
#include <vector>
#include "models.h"

class Spaceship {
  public:
    Spaceship();
    ~Spaceship();
    void Draw();
    void MoveLeft();
    void MoveRight();
    void FireLaser();
    std::vector<Models> lasers;

  private:
    Model player;
    Model laser;
    Vector3 position;
    float moveSpeed;
    float lastFireTime;
};