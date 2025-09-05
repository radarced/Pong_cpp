#include "../include/Ball.h"
#include <cmath>
#include <iostream>
#include "../include/gAMEprops.h"

void MoveBall(Ball& p_ball, float dt)
{ // so to invert my velocity vector i need to invert my velocity And my acceleration
  if (dt <= 0.0f)
    return; // defensive
  Vec2 Vf = p_ball.Velocity + (p_ball.Acceleration * dt);
  Vec2 NextPos = p_ball.Position + (Vf * dt);

  if (_CollideWall(NextPos))
  {
    _InvertBallMovement(p_ball);
  }

  Vf = p_ball.Velocity + (p_ball.Acceleration * dt); // vf = vi + at;

  p_ball.Velocity = Vf;

  p_ball.Position += (p_ball.Velocity * dt);

} // velocity will keep increasing every frame

bool _CollideWall(Vec2& NextPos)
{
  if (NextPos.y <= 0 || (NextPos.y + Ball::Height) >= HEIGHT)
  {
    return true;
  }
  return false;
}

void Accelerate(Vec2& Acceleartion)
{
  Acceleartion *= 1.1f;
}

void _InvertBallMovement(Ball& p_ball)
{
  p_ball.Velocity.y = -(p_ball.Velocity.y);
  p_ball.Acceleration.y = -(p_ball.Acceleration.y);
  Accelerate(p_ball.Acceleration);
}

void ResetBall(Ball& p_ball)
{
  p_ball.Acceleration = {0.0f, 0.0f};

  short Random = rand() % 4; // 0 or 1
  switch (Random)
  {
  case 0:
    /* code */
    p_ball.Velocity = {-100.0f, -100.0f};
    p_ball.Acceleration = {-10.0f, -10.0f};
    break;
  case 1:
    p_ball.Velocity = {100.0f, 100.0f};
    p_ball.Acceleration = {10.0f, 10.0f};
    break;
  case 2:
    p_ball.Velocity = {-100.0f, 100.0f};
    p_ball.Acceleration = {-10.0f, 10.0f};
    break;
  case 3:
    p_ball.Velocity = {100.0f, -100.0f};
    p_ball.Acceleration = {10.0f, -10.0f};
    break;
  }
}