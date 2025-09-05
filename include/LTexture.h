#ifndef LTEXTURE_H
#define LTEXTURE_H
#include <SDL.h>
#include <SDL_ttf.h>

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

  void RenderQuad(const SDL_FRect* DestRect, SDL_Renderer* INrenderer,
                  SDL_RendererFlip p_renderflip);
  bool LoadFromFile(const char* FilePath, SDL_Renderer*& INrenderer);
  // void RenderFromText();
  bool LoadAndConvert(const char* FilePath, SDL_Renderer*& INrenderer, SDL_Surface* destSurface);

  bool LoadFromText(const char* p_Text, SDL_Renderer* p_renderer, TTF_Font*);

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
  void SetAlpha(unsigned char p_a)
  {
    SDL_SetTextureAlphaMod(Tx, p_a);
  }

private:
  SDL_Texture* Tx;
  int mWidth;
  int mHeight;
}; // x , y , width , height , Tx = image data;
#endif