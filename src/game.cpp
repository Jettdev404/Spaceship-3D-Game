#include "game.h"
#include "raymath.h"
#include <limits.h>
#include <algorithm>

Game::Game() {
  InitAudioDevice();
  music = LoadMusicStream("src/audio/retro-game-music.wav");
  PlayMusicStream(music);
  explosionSound = LoadSound("src/audio/explosion.wav");
  gameOverSound = LoadSound("src/audio/game-over.wav");
  score = 0;
  isGameOver = false;
  meteorTimer = Timer(1, [=]{SpawnMeteors();}, true, true);
  meteorDeathTimer = Timer(0.25, [=]{DestroyMeteor();}, false, false);
  flashShader = LoadShader(0, TextFormat("src/shaders/flash.fs"));
  shaderLocation = GetShaderLocation(flashShader, "flash");
}

Game::~Game() {
  UnloadMusicStream(music);
  UnloadSound(explosionSound);
  UnloadSound(gameOverSound);
  CloseAudioDevice();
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
    if (meteor.active) meteor.Update(GetFrameTime());
  }
}

void Game::Update() {
  if (!isGameOver) {
    HandleInput();
    meteorTimer.Update();
    meteorDeathTimer.Update();
    CheckCollisions();
  }
}

void Game::HandleInput() {
  if (IsKeyDown(KEY_LEFT)) {
    if (spaceship.position.x > -2) spaceship.MoveLeft();
  }

  else if (IsKeyDown(KEY_RIGHT)) {
    if (spaceship.position.x < 2.2) spaceship.MoveRight();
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
  // player and meteor
  for (auto& meteor: meteors) {
    if (CheckCollisionSpheres(spaceship.position, 0.8, meteor.position, GetRandomFloat(0.6, 1.5))) {
      isGameOver = true;
      PlaySound(gameOverSound);
    }
  }

  // laser and meteor
  for (auto& laser: spaceship.lasers) {
    for (auto& meteor: meteors) {
      BoundingBox laserBoundingBox = GetMeshBoundingBox(laser.model.meshes[0]);
      BoundingBox collisionBoundingBox = BoundingBox(
        {Vector3Add(laserBoundingBox.min, laser.position), Vector3Add(laserBoundingBox.max, laser.position)}
      );

      if (CheckCollisionBoxSphere(collisionBoundingBox, meteor.position, GetRandomFloat(0.6, 1.5))) {
        // mark laser and meteor for deletion, play flash shader, sfx, and add to score
        laser.active = false;
        spaceship.lasers.erase(std::remove_if(spaceship.lasers.begin(), spaceship.lasers.end(), 
        [](const Models& laser) { return !laser.active; }), spaceship.lasers.end());

        meteor.active = false;
        meteorDeathTimer.Activate();
        PlaySound(explosionSound);
        meteor.model.materials[0].shader = flashShader;
        SetShaderValue(flashShader, shaderLocation, (float[2]){ 1, 0 }, SHADER_UNIFORM_VEC2);
        score += 5;
      }
    }
  }
}

void Game::DestroyMeteor() {
  // if meteor is not active, remove it from vector
  meteors.erase(std::remove_if(meteors.begin(), meteors.end(), 
  [](const Models& meteor) { return !meteor.active; }), meteors.end());
}

void Game::DrawScore() {
  DrawText(TextFormat("Score: %d", score), GetScreenWidth() - 150, GetScreenHeight() - 430, 28, BLACK);
}

void Game::DrawGameOver() {
  if (isGameOver) {
    // Reset music and play it when game restarts
    StopMusicStream(music);
    PlayMusicStream(music);
    if (IsKeyDown(KEY_ENTER)) {
      Reset();
    }
    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), BLACK);
    DrawText("Game Over", GetScreenWidth() / 2 - 90, GetScreenHeight() / 2 - 150, 36, RED);
    DrawText("Press Enter to Retry", GetScreenWidth() / 2 - 180, GetScreenHeight() / 2, 36, RED);
  }
}

void Game::Reset() {
  isGameOver = false;
  spaceship.position = {0, 0, 0};
  meteors.clear();
  score = 0;
}