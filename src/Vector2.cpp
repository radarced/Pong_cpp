#include "../include/Vector2.h"

void operator+=(Vec2& p_vec2, const Vec2 ConstVec2)
{
  p_vec2.x += ConstVec2.x;
  p_vec2.y += ConstVec2.y;
}

std::ostream& operator<<(std::ostream& p_ostream, const Vec2& p_vec)
{
  p_ostream << " ( " << p_vec.x << ", " << p_vec.y << ")" << "\n";
  return p_ostream;
}

void Vec2::operator+=(const Vec2 other)
{
  x += other.x;
  y += other.y;
};

void Vec2::operator+=(const float p_float)
{
  x += p_float;
  y += p_float;
}

void Vec2::operator*=(const Vec2& other)
{
  x *= other.x;
  y *= other.y;
}

void Vec2::operator*=(float p_float)
{
  x *= p_float;
  y *= p_float;
}

Vec2 operator+(const Vec2& lhs, float p_float)
{
  Vec2 result(lhs.x + p_float, lhs.y + p_float);
  return result;
}

Vec2 operator+(const Vec2& lhs, const Vec2& rhs)
{
  Vec2 result(lhs.x + rhs.x, lhs.y + rhs.y);
  return result;
}

Vec2 operator*(const Vec2& lhs, float p_float)
{
  Vec2 result(lhs.x * p_float, lhs.y * p_float);
  return result;
  // this is so stuff like (x,y) += (a,b) * scalar can be chained so that rhs is
  // examined and returns something for lhs and rhs to be operated upon
};