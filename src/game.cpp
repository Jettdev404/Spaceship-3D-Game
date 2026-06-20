#include "game.h"
#include <limits.h>

Game::Game() {
  // Using lambda to make a copy of SpawnMeteors() and call it instead of only returning invalid void type to Timer()
  meteorTimer = Timer(1, [=]{SpawnMeteors();}, true, true);
}

Game::~Game() {

}

void Game::Draw() {
  DrawGrid(10, 1);
  spaceship.Draw();

  for (auto& laser: spaceship.lasers) {
    // Stop drawing laser if it leaves camera bounds
    if (laser.position.z > -18) {
      laser.Draw();
      laser.Move(GetFrameTime());
    }
  }

  for (auto& meteor: meteors) {
    meteor.Draw();
    meteor.Update(GetFrameTime());
  }
}

void Game::Update() {
  HandleInput();
  meteorTimer.Update();
}

void Game::HandleInput() {
  if (IsKeyDown(KEY_LEFT)) {
    spaceship.MoveLeft();
  }

  else if (IsKeyDown(KEY_RIGHT)) {
    spaceship.MoveRight();
  }

  else if(IsKeyDown(KEY_SPACE)) {
    spaceship.FireLaser();
  }
}

float Game::GetRandomFloat(float min, float max) {
  return min + (max - min) * (float)GetRandomValue(0, INT_MAX) / (float)INT_MAX;
}

void Game::SpawnMeteors() {
  Model meteor = LoadModelFromMesh(GenMeshSphere(GetRandomFloat(0.6, 1.5), 8, 8));
  Texture2D texture = LoadTextureFromImage(GenImageChecked(2, 2, 1, 1, RED, GREEN));
  SetMaterialTexture(&meteor.materials[0], MATERIAL_MAP_DIFFUSE, texture);

  /* Randomized rotationAxis
  Vector3 rotAxis = {(float)GetRandomValue(0, 1), (float)GetRandomValue(0, 1), (float)GetRandomValue(0, 1)};
  Models meteorObj = Models(meteor, (Vector3){(float)GetRandomValue(-6, 7), 0, -5}, 
  (Vector3Equals(rotAxis, Vector3())) ? (Vector3){1, 1, 1} : rotAxis, 0, 1, {0, 0, 1});
  */

  Models meteorObj = Models(meteor, (Vector3){(float)GetRandomValue(-6, 7), 0, -5}, 
  (Vector3){1, 1, 1}, 0, 1, {0, 0, 1}, true);

  meteors.push_back(meteorObj);
}

void Game::CheckCollisions() {

}

void Game::HandleScore() {

}