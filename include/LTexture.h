#ifndef LTEXTURE_H
#define LTEXTURE_H
#include <SDL.h>

class LTexture
{
public:
  LTexture() : Tx(nullptr) {};

  ~LTexture()
  {
    SDL_DestroyTexture(Tx);
    Tx = nullptr;
  }

  void Render(int x, int y, SDL_Rect* clip, SDL_Renderer* INrenderer);
  void RenderQuad(const SDL_Rect* DestRect, SDL_Renderer* INrenderer);

  bool LoadFromFile(const char* FilePath, SDL_Renderer*& INrenderer);
  // void RenderFromText();
  bool LoadAndConvert(const char* FilePath, SDL_Renderer*& INrenderer, SDL_Surface* destSurface);

public:
  // trash one getters

  int GetWidth()
  {
    return this->mWidth;
  }
  int GetHeight()
  {
    return this->mHeight;
  }

private:
  SDL_Texture* Tx;
  int mWidth;
  int mHeight;
}; // x , y , width , height , Tx = image data;
#endif