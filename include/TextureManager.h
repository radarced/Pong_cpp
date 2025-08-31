#ifndef TXMANAGER_H
#define TXMANAGER_H
#include <unordered_map>
#include <SDL.h>
#include "LTexture.h"
#include <string>

class LTextureManager
{

public:
  // so this would basically load all textures free all textures
  // and give textures

  LTextureManager() = default;

  void LoadAll(SDL_Surface* WindowSurface);
  LTexture* GetTextureByID(const char*);
  void FreeAll();

  void SetRenderer(SDL_Renderer* p_Ren)
  {
    m_Ren = p_Ren;
  }

private:
  std::unordered_map<std::string, LTexture*> TxContainer;
  SDL_Renderer* m_Ren;
};

typedef LTextureManager TxMgr;

#endif