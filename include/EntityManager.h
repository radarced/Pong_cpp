#ifndef ENTITYMANAGER_H
#define ENTITYMANAGER_H
#include "Glider.h"
#include "Ball.h"
#include <SDL.h>
#include "RenderManager.h"
#include "RenderParam.h"
#include "ScoreManager.h"
#include "InputManager.h"

class Game;

class EntityManager
{

public:
  EntityManager(int p_W, int p_H)
      : WindowWidth(p_W), WindowHeight(p_H), m_GameMgr(nullptr), m_RenMgr(nullptr),
        m_ScrMgr(nullptr) {};

  // Entities Methods
  void UpdateAllEntities(float dt);
  void RenderAllEntities();

  // load Textures For Entities Function

  void ResetAllEntities();
  // WindowRelated Methods
  inline void setRenderer(SDL_Renderer* p_Ren)
  {
    m_Renderer = p_Ren;
  }

  inline void setRenMgr(RenMgr* p_Ren)
  {
    m_RenMgr = p_Ren;
  }

  inline void setScoreMgr(ScoreManager* p_ScrMgr)
  {
    m_ScrMgr = p_ScrMgr;
  }

  inline void setGameMgr(Game* p_GameMgr)
  {
    m_GameMgr = p_GameMgr;
  }
  inline void setInputMgr(InputManager* p_InputMgr)
  {
    m_InputMgr = p_InputMgr;
  }

  void OnWindowResize(int Widht, int Height); // update Widht,Height of Emanager

private:
  void UpdateGliders();
  bool CollisionChecker();
  bool _isrectcolliding();

private:
  // entities in the game would be ball , glider

  // the 2 Players
  Glider m_Glider1;
  Glider m_Glider2;

  // Ball
  Ball m_Ball;

  // lets just try and get 2 working paddles
  // ren
  SDL_Renderer* m_Renderer;

  // width , height to update the player pos accordingly;
  int WindowWidth, WindowHeight;

  // Reference of RenderManager
  RenMgr* m_RenMgr;

  // Reference of ScoreMgr - > will be used to invoke Score++ throguh eMgr
  ScoreManager* m_ScrMgr;

  // Reference of Game - > this is here because id rather let the game class be invoked and handle
  // events over from all mgrs rather than emgr trying to do its job
  Game* m_GameMgr;

  // Input Manager - > holding playerinput and emgr using state-driven-input would update the player
  InputManager* m_InputMgr;

private:
  void ResetEntitiesPos();
};

#endif