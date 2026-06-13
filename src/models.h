#pragma once
#include <raylib.h>

class Models {
  public:
    Models(Model model, Vector3 position, float speed, Vector3 direction = Vector3());
    ~Models();
    void Move(float deltaTime);
    void Update(float deltaTime);
    void Draw();

  protected:
    Model model;
    Vector3 position;
    float speed;
    Vector3 direction;
};