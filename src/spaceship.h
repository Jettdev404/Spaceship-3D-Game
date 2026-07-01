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
    Vector3 position;
    std::vector<Models> lasers;

  private:
    Model player;
    Model laser;
    float moveSpeed;
    float lastFireTime;
    Sound laserSound;
};