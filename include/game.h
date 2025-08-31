#ifndef GAME_H
#define GAME_H
#include <SDL.h>
#include "LTexture.h"
#include "EntityManager.h"
#include "RenderManager.h"
#include "TextureManager.h"
#include "ScoreManager.h"
#include "InputManager.h"

enum GameState
{
  GAME_STATEMENU,
  GAME_STATEPAUSED,
  GAME_STATERUNNING,
  GAME_STATEENDED
};

class Game
{
public:
  Game();
  void Run();
  bool Init();
  // void CleanUp();
  void Update(float dt);
  void Render();
  void Input(SDL_Event* e);

  bool LoadAssets();
  void Close();
  void InitGame();

  // all actual Game Related Functions
  void Score(TEAM p_Team);

private:
  void OnWindowResize();

  void RenderClear();
  void RenderPresent();

  void OnScore(TEAM p_Team);
  void ResetGame(); // reset Entities,Reset Score

private:
  SDL_Window* m_window;
  SDL_Renderer* m_renderer;
  bool gamerunning;
  // background image
  LTexture* m_Background_Image;

  // state
  GameState m_GameState;

  // EntityManager - > manages all entities rendering, update and positions NOT Game Data like is it
  // ending or starting
  EntityManager m_EntityManager;

  // RenderManager - > AllRendering is Done Here
  RenderManager m_RenderManager;

  // ScoreManager has observer pattern + scoremgr is used to just isoilate the score logic but its
  // invoked externally
  ScoreManager m_ScoreMgr;
  // TextureManager - > holds all textures , this will pass references to every other one
  TxMgr m_LTxMgr;

  // InputManager - > handles ui input , entity input
  InputManager m_inputmgr;

  // trahs
  int WidthW, HeightW;
};
#endif