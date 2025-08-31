#ifndef GLIDER_H
#define GLIDER_H
#include "Vector2.h"

struct Glider
{
  // vec2 - > position , velocity , acceleration

  Vec2 Position;
  Vec2 Velocity;
  Vec2 Acceleration;
  static const int Width = 20;
  static const int Height = 60;

  Glider(Vec2 p_Pos, Vec2 p_Vel, Vec2 p_Acceleration)
      : Position(p_Pos), Velocity(p_Vel), Acceleration(p_Acceleration) {};

  Glider() : Acceleration(0.0f, 0.0f), Position(), Velocity() {};
};

void MoveGlider(Glider& p_Glider, float dt);

void ResetGlider(Glider& p_Glider);

bool OutOfBounds(Vec2& Pos);

#endif