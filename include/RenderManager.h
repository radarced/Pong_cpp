#ifndef RENDER_H
#define RENDER_H
#include <SDL.h>
#include "Glider.h"
#include "Ball.h"
#include "TextureManager.h"
#include "RenderParam.h"

struct Entity_Textures
{

  LTexture* BallTx;
  LTexture* Red_Player;
  LTexture* Blue_Player;
};

struct WDimensions
{
  float WidthRatio, HeightRatio;
};

typedef SDL_Rect Rect;
struct Buttons;

class RenderManager
{
public:
  RenderManager() = default; // nullptr for m_Renderer i think

  void DrawFillRect(const Rect&);
  void DrawBall(Ball&);
  void DrawGlider(Glider&, RenderParam p_RenderParam);
  void setETextures();
  void DrawUi();

  inline void setLTxMgr(LTextureManager* p_TxMgr)
  {
    m_LTxMgr = p_TxMgr;
    setETextures();
  }

  inline void setRenderer(SDL_Renderer* p_Ren)
  {
    m_Renderer = p_Ren;
  }

  inline void SetUiPtrs(Buttons* p_buttons)
  {
    m_buttons = p_buttons;
    std::cout << (void*)m_buttons;
  }

  void OnWindowResize(float p_WidthRatio, float p_HeightRatio)
  {
    W_Dimension.WidthRatio = p_WidthRatio;
    W_Dimension.HeightRatio = p_HeightRatio;
  }

private:
  SDL_Renderer* m_Renderer;

  // this is used to load Reference Textures once
  LTextureManager* m_LTxMgr;

  // Enity textures are referenced through this struct
  Entity_Textures m_ETextures;

  // these are used so that i dont need to computed float and width ratios every render
  WDimensions W_Dimension;

  Buttons* m_buttons;
};

typedef RenderManager RenMgr;

#endif