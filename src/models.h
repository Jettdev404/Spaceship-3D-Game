#pragma once
#include <raylib.h>

class Models {
  public:
    Models(Model model, Vector3 position, float speed, Vector3 direction = Vector3());
    void Move();

  private:
};