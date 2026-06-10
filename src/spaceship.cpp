#include <raylib.h>
#include "spaceship.h"

Spaceship::Spaceship() {
  player = LoadModel("models/ship.glb");
  position = Vector3();
  moveSpeed = 5;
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