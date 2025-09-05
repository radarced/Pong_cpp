#include "../include/game.h"
#include "../include/gAMEprops.h"
#include <SDL_image.h>
#include <cmath>
#include <iostream>
#include <SDL_ttf.h>

// so i want the background to be rendered using a texture;
// we'll have an entity Manager;
// A State Enum;
//
template <typename T> void LogT(T a, const char* Message);

Game::Game()
    :

      m_window(nullptr), m_renderer(nullptr), m_GameState(GAME_STATEMENU),
      m_EntityManager(WIDTH, HEIGHT), gamerunning(true)
{
  if (this->Init())
  {
    if (this->LoadAssets())
    {
      srand(time(NULL));
      this->InitGame();
      this->Run();
    }
  }
  else
  {
    SDL_Log("sdl did not init lolololol");
    Close();
  }
};

void Game::Run()
{ // main game loop
  SDL_Event e;
  auto StartTick = SDL_GetTicks(); // 32 bit int meaning = 4 byte integer
  while (gamerunning)
  {
    // check state and run correspondingly < - seems alot of work
    while (SDL_PollEvent(&e))
    {
      if (e.type == SDL_QUIT)
      {
        gamerunning = false;
      }
      else
      {
        // Input
        this->Input(&e);
      }
    }
    RenderClear();

    auto DiffrenceOFTime = SDL_GetTicks() - StartTick;
    float dt = (float)DiffrenceOFTime / 1000.0f;
    StartTick = SDL_GetTicks();
    this->Update(dt);
    this->Render();
    // check score if score > maxscore then end game for now

    RenderPresent();

    if (DiffrenceOFTime < 16)
    {
      SDL_Delay(DiffrenceOFTime);
    }
  }
  Close();
}

// EM - > Textures and Entities ; we could have an enum representing each texture type

void Game::OnWindowResize()
{
  SDL_Surface* WindowSurface = SDL_GetWindowSurface(this->m_window);
  WidthW = WindowSurface->w;
  HeightW = WindowSurface->h;

  float WidthRatio = (float)WidthW / WIDTH;
  float HeightRatio = (float)HeightW / HEIGHT;

  // Wh - Rh = empty space at right and /2 is to give left and right equal space
  m_RenderManager.OnWindowResize(WidthRatio, HeightRatio);
  m_EntityManager.OnWindowResize(WindowSurface->w, WindowSurface->h);
}

void Game::Render()
{ // check state and run accordingly;
  // so we want to set the proper aspect ratio 3 : 2 to our 4 : 3 window;
  SDL_FRect DestRect = {0.0f, 0.0f, (float)WidthW, (float)HeightW};
  this->m_Background_Image->RenderQuad(&DestRect, this->m_renderer, SDL_FLIP_HORIZONTAL);
  switch (m_GameState)
  {
  case GAME_STATERUNNING:
    m_EntityManager.RenderAllEntities();
    // render Score,Wins;
    m_RenderManager.DrawUi();
    break;
  case GAME_STATEENDED:
    m_EntityManager.RenderAllEntities();
    // render PlayAgain,Menu,Entities!;
    break;
  case GAME_STATEMENU:
    // Render PlayNew,Quit
    break;
  case GAME_STATEPAUSED:
    m_EntityManager.RenderAllEntities();
    // Render Menu,Resume
    break;
  default:

    break;
  }
}

void Game::Update(float dt)
{
  // check state
  switch (m_GameState)
  {
  case GAME_STATERUNNING:
    m_EntityManager.UpdateAllEntities(dt);
    break;
  case GAME_STATEENDED:
    break;
  case GAME_STATEMENU:
    // for now just nothing!
    break;
  case GAME_STATEPAUSED:
    // for now just nothing!
    break;
  default:

    break;
  }
}

bool Game::LoadAssets()
{
  bool success = true;
  // where will the backgorund img live? - > gameclass

  m_LTxMgr.SetRenderer(m_renderer);

  SDL_Surface* WindowSurface = SDL_GetWindowSurface(this->m_window);
  if (WindowSurface == NULL)
  {
    success = false;
    return success;
  }
  else
  {
    m_LTxMgr.LoadAll(WindowSurface);
    if (m_FontMgr.LoadAll())
    {
      printf("woohoo fonts loaded in %s", TTF_GetError());
    }
    else
    {
      success = false;
      printf("fonts could not be loaded%s", TTF_GetError());
    }
    this->m_Background_Image = m_LTxMgr.GetTextureByID("background");
  }

  // "0" = nearest pixel (default), "1" = linear (smooth), "2" = anisotropic (if supported)

  // get both window aspect ratio to img aspect ratio + Wheight / imgheight

  return success;
}

void Game::Input(SDL_Event* e)
{
  if (e->key.repeat == 0)
  {
    switch (this->m_GameState)
    {
    case GAME_STATEMENU:
      // for now just check if a certain key pressed - > change state
      if (e->key.keysym.sym == SDLK_SPACE)
      { // Start Game on Spacebar
        m_GameState = GAME_STATERUNNING;
        ResetGame(); // it'll load by itself!
      }
      else if (e->key.keysym.sym == SDLK_x)
      { // quit game On x
        gamerunning = false;
      }
      break;

    case GAME_STATEPAUSED:
      if (e->key.keysym.sym == SDLK_SPACE)
      { // Start Game on Spacebar
        m_GameState = GAME_STATERUNNING;
        m_inputmgr.ResetInput();
      }
      else if (e->key.keysym.sym == SDLK_x)
      { // Go To Menu On x
        m_GameState = GAME_STATEMENU;
      }
      break;
    case GAME_STATERUNNING:
      m_inputmgr.Input(e);
      if (e->key.keysym.sym == SDLK_SPACE)
      { // Puase Game on Spacebar
        m_GameState = GAME_STATEPAUSED;
      }
      break;
    case GAME_STATEENDED:
      if (e->key.keysym.sym == SDLK_SPACE)
      { // Start Game on Spacebar
        m_GameState = GAME_STATERUNNING;
        m_inputmgr.ResetInput();
        ResetGame(); // it'll load by itself!
      }
      else if (e->key.keysym.sym == SDLK_x)
      { // Go To Menu On x
        m_GameState = GAME_STATEMENU;
      }
      break;
    default:
      std::cout << "UNDEFINED STATE" << "\n";
      break;
    }
  }
  if (e->window.event == SDL_WINDOWEVENT_RESIZED)
  { // on resize;
    OnWindowResize();
  }
}

void Game::Score(TEAM p_Team)
{
  m_ScoreMgr.IncrementScore(p_Team);
  m_EntityManager.ResetAllEntities();
  this->OnScore(p_Team);
  m_inputmgr.ResetInput();
}

void Game::OnScore(TEAM p_Team)
{
  // if ScoreMgr.TeamWin() then reset game else
  if (m_ScoreMgr.TeamWin(p_Team)) // game ended!;
  {                               // team Won!
    m_ScoreMgr.ResetScore();
    m_GameState = GAME_STATEENDED;
  }
  // Update Score Ui + WhoWon;
  m_uimgr.LoadAll();
}

void Game::RenderClear()
{
  SDL_SetRenderDrawColor(this->m_renderer, 0x00, 0x00, 0x00, 0x44);
  SDL_RenderClear(this->m_renderer);
}

void Game::RenderPresent()
{
  SDL_RenderPresent(this->m_renderer);
}

void Game::InitGame()
{
  m_EntityManager.setRenderer(m_renderer);
  m_RenderManager.setRenderer(m_renderer);
  OnWindowResize(); // this is to just start off the game

  m_RenderManager.setLTxMgr(&m_LTxMgr);

  m_EntityManager.setRenMgr(&m_RenderManager);
  m_EntityManager.setScoreMgr(&m_ScoreMgr);
  m_EntityManager.setGameMgr(this);
  m_EntityManager.setInputMgr(&m_inputmgr);

  // all uimgr setters
  m_uimgr.SetTxMgr(&m_LTxMgr);
  m_uimgr.SetRen(m_renderer);
  m_uimgr.SetFontMgr(&m_FontMgr);
  m_uimgr.GetFont();
  m_uimgr.SetRenMgr(&m_RenderManager);
  m_uimgr.SetScoreMgr(&m_ScoreMgr);
  m_uimgr.LoadAll();
  // HEY DONT TOUCH THIS ^^ the order matters....
  m_EntityManager.ResetAllEntities();
}

void Game::ResetGame()
{
  m_EntityManager.ResetAllEntities();
  m_ScoreMgr.ResetScore();
}

void Game::Close()
{
  m_LTxMgr.FreeAll();
  m_FontMgr.DeleteAll();
  IMG_Quit();
  SDL_Quit();
  TTF_Quit();
}

template <typename T> void LogT(T a, const char* Message)
{
  std::cout << Message << a << "\n";
}

bool Game::Init() // sdl image subsystem window , renderer
{
  bool success = false;
  if ((SDL_Init(SDL_INIT_EVERYTHING)) != 0) // if 0;
  {
    return success;
  }
  this->m_window = SDL_CreateWindow("DEAD RAOILS", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
                                    WIDTH, HEIGHT, SDL_WINDOW_RESIZABLE);
  if (this->m_window == nullptr)
  {

    SDL_Log("vefry cpool window error not init");
    return success;
  };
  this->m_renderer = SDL_CreateRenderer(this->m_window, -1, SDL_RENDERER_ACCELERATED);
  if (this->m_renderer == nullptr)
  {

    SDL_Log("vefry cpool renderer error not init");
    return success;
  };

  int imgFlags = IMG_INIT_PNG;
  if (!(IMG_Init(imgFlags) & imgFlags))
  {
    SDL_Log("osaodosafoasjofsaj");
    return success;
  }
  int jpgFlags = IMG_INIT_JPG; // this allows me to load in jpg format images
  if (!(IMG_Init(jpgFlags) & jpgFlags))
  { // it returns the flag so if we were to take an AND gate of both conditions then the flag & flag
    // == true; not flag & flag == false; hence it wokrs!
    SDL_Log("oof", IMG_GetError());
    return success;
  }
  if (TTF_Init() == -1)
  { // couldnt intialize TTF
    std::cout << "TTF could not be initialized\n" << TTF_GetError();
  }

  SDL_SetRenderDrawColor(this->m_renderer, 0x00, 0x00, 0xFF, 0xF9);
  success = true;
  SDL_Log("%g", success);
  return success;
}