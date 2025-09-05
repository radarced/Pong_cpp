#include "../include/RenderManager.h"
#include "../include/UiManager.h"

void RenderManager::DrawFillRect(const Rect& p_Rect)
{ // top level const doesnt indicate that the actual buffer in const or not
  SDL_RenderFillRect(m_Renderer, &p_Rect);
}

void RenderManager::DrawUi()
{
  const SDL_FRect UiRender = {m_buttons->BlueText.Position.x * W_Dimension.WidthRatio,
                              m_buttons->BlueText.Position.y * W_Dimension.HeightRatio,
                              m_buttons->BlueText.Rect.x * W_Dimension.WidthRatio,
                              m_buttons->BlueText.Rect.y * W_Dimension.HeightRatio};

  m_buttons->BlueText.m_Tex->RenderQuad(&UiRender, m_Renderer, SDL_FLIP_NONE);

  const SDL_FRect UiRender1 = {m_buttons->RedText.Position.x * W_Dimension.WidthRatio,
                               m_buttons->RedText.Position.y * W_Dimension.HeightRatio,
                               m_buttons->RedText.Rect.x * W_Dimension.WidthRatio,
                               m_buttons->RedText.Rect.y * W_Dimension.HeightRatio};

  m_buttons->RedText.m_Tex->RenderQuad(&UiRender1, m_Renderer, SDL_FLIP_NONE);
}

void RenderManager::DrawBall(Ball& p_ball)
{

  const SDL_FRect BallRender = {
      (p_ball.Position.x * W_Dimension.WidthRatio), (p_ball.Position.y * W_Dimension.HeightRatio),
      (p_ball.Width * W_Dimension.WidthRatio), (p_ball.Height * W_Dimension.HeightRatio)};

  m_ETextures.BallTx->RenderQuad(&BallRender, m_Renderer, SDL_FLIP_NONE);
}

void RenderManager::DrawGlider(Glider& p_Glider, RenderParam p_RenderParam)
{
  // for glider Render
  const SDL_FRect GliderRender = {(p_Glider.Position.x * W_Dimension.WidthRatio),
                                  (p_Glider.Position.y * W_Dimension.HeightRatio),
                                  (Glider::Width * W_Dimension.WidthRatio),
                                  (Glider::Height * W_Dimension.HeightRatio)};

  if (p_RenderParam == BLUE_PLAYER)
  {
    m_ETextures.Blue_Player->RenderQuad(&GliderRender, m_Renderer, SDL_FLIP_NONE);
  }
  else
  {
    m_ETextures.Red_Player->RenderQuad(&GliderRender, m_Renderer, SDL_FLIP_HORIZONTAL);
  }
}

void RenderManager::setETextures()
{
  m_ETextures.BallTx = m_LTxMgr->GetTextureByID("ball");
  m_ETextures.Blue_Player = m_LTxMgr->GetTextureByID("blueplayer");
  m_ETextures.Red_Player = m_LTxMgr->GetTextureByID("redplayer");
}