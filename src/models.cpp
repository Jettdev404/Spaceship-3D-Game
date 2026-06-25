#include "models.h"
#include "raylib.h"

Models::Models(Model model, Vector3 position, Vector3 rotationAxis, float rotationAngle, float speed, Vector3 direction, bool allowRot) {
  this->model = model;
  this->position = position;
  this->rotationAxis = rotationAxis;
  this->rotationAngle = rotationAngle;
  this->speed = speed;
  this->direction = direction;
  this->allowRot = allowRot;
  active = true;
}

Models::~Models() {
  
}

void Models::Move(float deltaTime) {
  position.x += direction.x * speed * deltaTime;
  position.y += direction.y * speed * deltaTime;
  position.z += direction.z * speed * deltaTime;
  if (allowRot) rotationAngle += 80 * deltaTime;
}

void Models::Update(float deltaTime) {
  Move(deltaTime);
}

void Models::Draw() {
  DrawModelEx(model, position, rotationAxis, rotationAngle, {1, 1, 1}, WHITE);
}