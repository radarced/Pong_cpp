#include "../include/EntityManager.h"
#include <iostream>
#include "../include/gAMEprops.h"
#include "../include/RenderManager.h"
#include "../include/game.h"

void LogQuad(const SDL_Rect* Rect)
{
  std::cout << Rect->x << "," << Rect->y << "," << Rect->w << "," << Rect->h << ",\n";
}
void EntityManager::UpdateAllEntities(float dt)
{ // so On Input - > update Velocity Of glider on KeyUp - > make it back to {0,0}!;
  UpdateGliders();
  MoveGlider(m_Glider1, dt);
  MoveGlider(m_Glider2, dt);
  MoveBall(m_Ball, dt);
  // if collision change vel;
  if (CollisionChecker())
  { // if collision invert Velocity
    m_Ball.Acceleration = {-m_Ball.Acceleration.x, -m_Ball.Acceleration.y};
    m_Ball.Velocity = {-m_Ball.Velocity.x, -m_Ball.Velocity.y};
  }
  if (m_Ball.Position.x <= 0)
  { // Ball goes to left side
    m_GameMgr->Score(TEAM_BLUE);
  }
  else if (m_Ball.Position.x >= WIDTH)
  { // Ball goes to Right Side
    m_GameMgr->Score(TEAM_RED);
  }
}

bool EntityManager::CollisionChecker()
{
  if (m_Glider1.Position.x + m_Glider1.Width > m_Ball.Position.x &&
      m_Ball.Position.x + m_Ball.Width > m_Glider1.Position.x &&
      m_Ball.Position.y + m_Ball.Height > m_Glider1.Position.y &&
      m_Ball.Position.y < m_Glider1.Position.y + m_Glider1.Height)
  { // glider1 is colliding with balL!
    return true;
  }
  if (m_Glider2.Position.x + m_Glider2.Width > m_Ball.Position.x &&
      m_Ball.Position.x + m_Ball.Width > m_Glider2.Position.x &&
      m_Ball.Position.y + m_Ball.Height > m_Glider2.Position.y &&
      m_Ball.Position.y < m_Glider2.Position.y + m_Glider2.Height)
  {
    return true;
  }
  return false;
}

void EntityManager::OnWindowResize(int NewWidht, int NewHeight)
{
  WindowWidth = NewWidht;
  WindowHeight = NewHeight;
  ResetEntitiesPos();
}

void EntityManager::ResetEntitiesPos()
{

  Vec2 BallBasePos(WIDTH / 2, HEIGHT / 2);
  this->m_Ball.Position = BallBasePos;

  Vec2 glider1Pos((20), HEIGHT / 2);
  m_Glider1.Position = glider1Pos;

  Vec2 glider2Pos((WIDTH - Glider::Width), HEIGHT / 2);
  m_Glider2.Position = glider2Pos;
}

void EntityManager::ResetAllEntities()
{

  ResetEntitiesPos();

  ResetBall(m_Ball);
  ResetGlider(m_Glider1);
  ResetGlider(m_Glider2);
}

void EntityManager::RenderAllEntities()
{ // so consider the window has resized what am i supposed to do when rendering my entities
  // i have my background Image

  float WidthRatio = (float)WindowWidth / WIDTH;
  float HeightRatio = (float)WindowHeight / HEIGHT;

  // for ball Render
  SDL_SetRenderDrawColor(this->m_Renderer, 218, 242, 142, 0xFF);

  m_RenMgr->DrawBall(m_Ball);
  m_RenMgr->DrawGlider(m_Glider1, BLUE_PLAYER);
  m_RenMgr->DrawGlider(m_Glider2, RED_PLAYER);
}
void EntityManager::UpdateGliders()
{
  PlayerInput& _pInput = m_InputMgr->playerinput;

  const float PaddleSpeed = 300.0f; // units per second

  // --- Blue Paddle (right side) ---
  if (_pInput.BlueUp && !_pInput.BlueDown)
  {
    m_Glider2.Velocity = {0, -PaddleSpeed};
  }
  else if (_pInput.BlueDown && !_pInput.BlueUp)
  {
    m_Glider2.Velocity = {0, PaddleSpeed};
  }
  else
  {
    m_Glider2.Velocity = {0, 0};
  }

  // --- Red Paddle (left side) ---
  if (_pInput.RedUp && !_pInput.RedDown)
  {
    m_Glider1.Velocity = {0, -PaddleSpeed};
  }
  else if (_pInput.RedDown && !_pInput.RedUp)
  {
    m_Glider1.Velocity = {0, PaddleSpeed};
  }
  else
  {
    m_Glider1.Velocity = {0, 0};
  }
}

// TRASH CNA :
// void EntityManager::ResizeEntities(float WidthRatio, float HeightRatio)
// { // YOU DONT RESIZE ENTITIES POSITION U RENDER DIFFRENTLY

//   Vec2 Ratio(WidthRatio, HeightRatio);

//   m_Ball.Position *= Ratio;
//   m_Glider1.Position *= Ratio;
//   m_Glider2.Position *= Ratio;
// }