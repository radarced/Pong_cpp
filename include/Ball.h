#ifndef BALL_H
#define BALL_H
#include "Vector2.h"

struct Ball
{
  // vec2 - > position , velocity , acceleration

  Vec2 Position;
  Vec2 Velocity;
  Vec2 Acceleration; // acceleration is vector because the components require diffrent acclearation
  static const int Width = 28;
  static const int Height = 28;

  Ball(Vec2 p_Pos, Vec2 p_Vel, Vec2 p_Acceleration)
      : Position(p_Pos), Velocity(p_Vel), Acceleration(p_Acceleration) {};

  Ball() : Acceleration(0.01f, 0.01f), Position(), Velocity() {};
};

void MoveBall(Ball& p_ball, float dt);

void ResetBall(Ball& p_ball);
// use functions to update render the ball NOT class methods;

// Movement Related Functions
bool _CollideWall(Vec2& NextPos);
void _InvertBallMovement(Ball& p_ball);
void Accelerate(Vec2& Acceleration);

#endif