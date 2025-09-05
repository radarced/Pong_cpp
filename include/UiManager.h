#ifndef UIMGR_H
#define UIMGR_H
class LTextureManager;
#include "LTexture.h"
#include "Vector2.h"
#include "RenderManager.h"
#include "FontManager.h"
#include "ScoreManager.h"
// this i would say just completes task doesnt actually hold any information
// whos gonna hold the fonts?;maybe FontMgr; + ill initialize TTF in game.cpp but load in fonts in a
// diffrent .cpp

struct Text
{
  LTexture* m_Tex = nullptr;
  Vec2 Position;
  Vec2 Rect;
};

struct Button
{
  LTexture* m_Tex; // the actual button texture;
  Vec2 Position;
  Text m_buttontext;
  Vec2 OuterRect;
};

struct Buttons
{
  // Button Menu;
  // Button PlayAgain;
  // Button Resume;
  // Button Quit;
  Text RedText;
  Text BlueText;
};

class UiManager
{
public:
  UiManager() : m_LTxMgr(nullptr), lazyfont(nullptr), m_fntmgr(nullptr) {};
  void LoadAll();

public: // setters / small funcs
  void SetTxMgr(LTextureManager* p_LTxMgr)
  {
    m_LTxMgr = p_LTxMgr;
  }

  void SetRenMgr(RenderManager* p_renmgr)
  {
    p_renmgr->SetUiPtrs(&m_buttons);
  }

  void SetRen(SDL_Renderer* p_renderer)
  {
    m_ren = p_renderer;
  }

  void SetFontMgr(FontManager* p_fntmgr)
  {
    m_fntmgr = p_fntmgr;
  }

  void SetScoreMgr(ScoreManager* p_ScrMgr)
  {
    m_ScrMgr = p_ScrMgr;
  }

  void GetFont()
  {
    lazyfont = m_fntmgr->GetFontById("lazy");
  }

private:
  LTextureManager* m_LTxMgr;

  FontManager* m_fntmgr;

  Buttons m_buttons;

  TTF_Font* lazyfont;

  SDL_Renderer* m_ren;

  ScoreManager* m_ScrMgr;
};

#endif