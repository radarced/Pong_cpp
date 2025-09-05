#include "../include/UiManager.h"
#include "../include/gAMEprops.h"
void UiManager::LoadAll()
{
  if (m_buttons.BlueText.m_Tex != nullptr && m_buttons.RedText.m_Tex != nullptr)
  {
    delete m_buttons.BlueText.m_Tex;
    delete m_buttons.RedText.m_Tex;
  }
  // its a struct iwht a tx + x,y
  m_buttons.BlueText.m_Tex = new LTexture();
  // this is heap allocated for some reason?
  std::string BlueScore = "BlueScore" + std::to_string(m_ScrMgr->GetBlueScore()) + "," +
                          std::to_string(m_ScrMgr->GetBlueWin());
  if (m_buttons.BlueText.m_Tex->LoadFromText(BlueScore.c_str(), m_ren, lazyfont))
  {

    m_buttons.BlueText.Position = {WIDTH * 0.2f, HEIGHT * 0.2f};
    m_buttons.BlueText.Rect = {(float)m_buttons.BlueText.m_Tex->GetWidth(),
                               (float)m_buttons.BlueText.m_Tex->GetHeight()};
    m_buttons.BlueText.m_Tex->SetAlpha(100);
  }

  m_buttons.RedText.m_Tex = new LTexture();
  std::string RedScore = "RedScore" + std::to_string(m_ScrMgr->GetRedScore()) + "," +
                         std::to_string(m_ScrMgr->GetRedWin());
  if (m_buttons.RedText.m_Tex->LoadFromText(RedScore.c_str(), m_ren, lazyfont))
  {

    m_buttons.RedText.Position = {WIDTH * 0.7f, HEIGHT * 0.7f};
    m_buttons.RedText.Rect = {(float)m_buttons.RedText.m_Tex->GetWidth(),
                              (float)m_buttons.RedText.m_Tex->GetHeight()};
    m_buttons.RedText.m_Tex->SetAlpha(100);
  }
}