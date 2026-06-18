#include "game.h"
#include "raylib.h"
#include <limits.h>
//#include <iostream>

Game::Game() {
  // Using lamba to make a copy of SpawnMeteors() and call it instead of only returning void to Timer()
  meteorTimer = Timer(3, [=]{SpawnMeteors();}, true, true);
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

  for (auto& met: meteors) {
    met.Draw();
    met.Move(GetFrameTime());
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
  Models meteorObj = Models(meteor, (Vector3){(float)GetRandomValue(-6, 7), 0, -5}, Vector3(), 0, 1, {0, 0, 1});
  meteors.push_back(meteorObj);
}

void Game::CheckCollisions() {

}

void Game::HandleScore() {

}