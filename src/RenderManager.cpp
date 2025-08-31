#include "../include/RenderManager.h"

void RenderManager::DrawFillRect(const Rect& p_Rect)
{ // top level const doesnt indicate that the actual buffer in const or not
  SDL_RenderFillRect(m_Renderer, &p_Rect);
}

void RenderManager::DrawBall(Ball& p_ball)
{

  const SDL_Rect BallRender = {(int)(p_ball.Position.x * W_Dimension.WidthRatio),
                               (int)(p_ball.Position.y * W_Dimension.HeightRatio),
                               (int)(p_ball.Width * W_Dimension.WidthRatio),
                               (int)(p_ball.Height * W_Dimension.HeightRatio)};

  m_ETextures.BallTx->RenderQuad(&BallRender, m_Renderer);
}

void RenderManager::DrawGlider(Glider& p_Glider, RenderParam p_RenderParam)
{
  // for glider Render
  const SDL_Rect GliderRender = {(int)(p_Glider.Position.x * W_Dimension.WidthRatio),
                                 (int)(p_Glider.Position.y * W_Dimension.HeightRatio),
                                 (int)(Glider::Width * W_Dimension.WidthRatio),
                                 (int)(Glider::Height * W_Dimension.HeightRatio)};

  if (p_RenderParam == BLUE_PLAYER)
  {
    m_ETextures.Blue_Player->RenderQuad(&GliderRender, m_Renderer);
  }
  else
  {
    m_ETextures.Red_Player->RenderQuad(&GliderRender, m_Renderer);
  }
}

void RenderManager::setETextures()
{
  m_ETextures.BallTx = m_LTxMgr->GetTextureByID("ball");
  m_ETextures.Blue_Player = m_LTxMgr->GetTextureByID("blueplayer");
  m_ETextures.Red_Player = m_LTxMgr->GetTextureByID("redplayer");
}