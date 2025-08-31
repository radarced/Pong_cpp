#ifndef VEC2_H
#define VEC2_H
#include <iostream>

struct Vec2
{
  float x, y;

  Vec2(float p_x, float p_y) : x(p_x), y(p_y) {};

  Vec2() : x(0.0f), y(0.0f) {};

  // this cant be static member func (x,y) + (a,b) = (x + a, y + b);
  void operator+=(const Vec2 other);

  // (x,y) * scalar = (x * sclar , y * scalar)

  void operator+=(const float p_float);

  void operator*=(const Vec2& other);

  void operator*=(float p_float);
};

Vec2 operator+(const Vec2& lhs, float p_float);

Vec2 operator+(const Vec2& lhs, const Vec2& rhs);

Vec2 operator*(const Vec2& lhs, float p_float);

std::ostream& operator<<(std::ostream& p_ostream, const Vec2& p_vec);

#endif