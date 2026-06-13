#include "models.h"

Models::Models(Model model, Vector3 position, float speed, Vector3 direction) {
  this->model = model;
  this->position = position;
  this->speed = speed;
  this->direction = direction;
}

Models::~Models() {

}

void Models::Move(float deltaTime) {
  position.x += direction.x * speed * deltaTime;
  position.y += direction.y * speed * deltaTime;
  position.z += direction.z * speed * deltaTime;
}

void Models::Update(float deltaTime) {
  Move(deltaTime);
}

void Models::Draw() {
  DrawModel(model, position, 1, WHITE);
}