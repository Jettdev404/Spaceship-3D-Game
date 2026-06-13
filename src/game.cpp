#include "game.h"
#include "raylib.h"

Game::Game() {
  
}

Game::~Game() {

}

void Game::Draw() {
  DrawGrid(10, 1);
  spaceship.Draw();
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
}

void Game::HandleScore() {

}