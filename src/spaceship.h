#pragma once
#include <raylib.h>

class Spaceship {
  public:
    Spaceship();
    ~Spaceship();
    void Draw();
    void MoveLeft();
    void MoveRight();
    void FireLaser();

  private:
    Model player;
    Vector3 position;
    float moveSpeed;
};