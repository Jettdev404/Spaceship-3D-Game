#include "spaceship.h"
#include "raylib.h"

Spaceship::Spaceship() {
  player = LoadModel("models/ship.glb");
  laser = LoadModel("models/rupee.gltf");
  position = Vector3();
  moveSpeed = 5;
  //lastFireTime = 0;
}

Spaceship::~Spaceship() {

}

void Spaceship::Draw() {
  DrawModel(player, position, 1, WHITE);
}

void Spaceship::MoveLeft() {
  position.x += -moveSpeed * GetFrameTime();
  position.z += moveSpeed * GetFrameTime();
}

void Spaceship::MoveRight() {
  position.x += moveSpeed * GetFrameTime();
  position.z += -moveSpeed * GetFrameTime();
}

void Spaceship::FireLaser() {
  if (GetTime() - lastFireTime >= 0.5) {
    lastFireTime = GetTime();
    lasers.push_back(Models(laser, {position.x, position.y, position.z - 1}, {1, 0, 0}, 90, 3, {0, 0, -1}));
  }
}