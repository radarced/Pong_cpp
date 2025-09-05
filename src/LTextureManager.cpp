#include "../include/TextureManager.h"
#include <iostream>

void LTextureManager::LoadAll(SDL_Surface* p_WinSurface)
{
  LTexture* PtrToHeapTx = new LTexture();
  PtrToHeapTx->LoadFromFile("./assets/Blue_Player.bmp", m_Ren);
  TxContainer["blueplayer"] = PtrToHeapTx;

  // so basically i used one ptr ( on stack ) to point to a heap location
  PtrToHeapTx = new LTexture();
  PtrToHeapTx->LoadFromFile("./assets/Red_Player.bmp", m_Ren);
  TxContainer["redplayer"] = PtrToHeapTx;

  PtrToHeapTx = new LTexture();
  PtrToHeapTx->LoadFromFile("./assets/ball.bmp", m_Ren);
  TxContainer["ball"] = PtrToHeapTx;

  PtrToHeapTx = new LTexture();
  PtrToHeapTx->LoadFromFile("./assets/Button.bmp", m_Ren);
  TxContainer["button"] = PtrToHeapTx;

  PtrToHeapTx = new LTexture();
  if (PtrToHeapTx->LoadAndConvert("./assets/Background.bmp", m_Ren, p_WinSurface))
  {
    SDL_Log("yay backgorund image loaded");
    TxContainer["background"] = PtrToHeapTx;
  }
  else
  {
    delete PtrToHeapTx;
  }
  // ui
}

LTexture* LTextureManager::GetTextureByID(const char* Id)
{
  if (TxContainer.find(Id) != TxContainer.end())
  { // ^ this is basically how u check if soemthing exists
    std::cout << SDL_GetError() << TxContainer.at(Id)->GetWidth() << "\n";
    return (TxContainer.at(Id));
  }
  else
  {
    return nullptr;
  }
}

void LTextureManager::FreeAll()
{ // this would remove all textures from the game
  // only call if u truly have ended the game;
  for (auto i = TxContainer.begin(); i != TxContainer.end(); i++)
  {
    delete i->second;
  }
}

// std::unordered_map is a container that stores buckets like buckets ig are
//  just <key,value> but for this all i care abt is that to iterate we dont have
//  a proper iterator cuz its not contagious so they give us iterators like
//  "pair" which holds the key and value; map.begin() <- first el
//  map.end() <- last el