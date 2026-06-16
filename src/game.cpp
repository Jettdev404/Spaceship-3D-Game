#include "game.h"
#include "raylib.h"

Game::Game() {
  
}

Game::~Game() {

}

void Game::Draw() {
  DrawGrid(10, 1);
  spaceship.Draw();

  for (auto& laser: spaceship.lasers) {
    if (laser.position.z > -18) {
      laser.Draw();
      laser.Move(GetFrameTime());
    }
  }
}

void Game::Update() {
  HandleInput();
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

void Game::HandleScore() {

}