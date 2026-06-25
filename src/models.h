#pragma once
#include <raylib.h>

class Models {
  public:
    Models(Model model, Vector3 position, Vector3 rotationAxis = Vector3(), float rotationAngle = 0, float speed = 0, Vector3 direction = Vector3(), bool allowRot = false);
    ~Models();
    void Move(float deltaTime);
    void Update(float deltaTime);
    void Draw();
    Model model;
    Vector3 position;
    bool active;

  private:
    Vector3 rotationAxis;
    float rotationAngle;
    float speed;
    Vector3 direction;
    bool allowRot;
};