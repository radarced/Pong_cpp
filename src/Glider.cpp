#include "../include/Glider.h"

void MoveGlider(Glider& p_Glider, float dt)
{
  // 2. Update position with new velocity
  Vec2 NextPos = p_Glider.Position + (p_Glider.Velocity * dt);

  // 3. Check bounds
  if (!OutOfBounds(NextPos))
  {
    p_Glider.Position = NextPos;
  }
}

bool OutOfBounds(Vec2& Pos)
{
  if (Pos.y <= 0 || Pos.y + Glider::Height >= 600)
  {
    return true;
  }
  return false;
}

void ResetGlider(Glider& p_Glider)
{ // resets Acceleration

  p_Glider.Acceleration = {0, 1000.0f};
  p_Glider.Velocity = {0, 0};
}