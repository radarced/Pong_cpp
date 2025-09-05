#include "../include/LTexture.h" // textures are better versions of surface
// i think surfaces are more cpu based while tx arent
#include <SDL_image.h>
#include <iostream>
#include <unistd.h> // For getcwd

void LogQuad(SDL_Rect* Rect);

bool LTexture::LoadFromFile(const char* FilePath, SDL_Renderer*& INrenderer)
{
  bool success = false;
  SDL_Surface* Temp = IMG_Load(FilePath);
  if (NULL == Temp)
  {
    SDL_Log("File path is incorrect");
    return success;
  }
  SDL_SetColorKey(Temp, SDL_TRUE, SDL_MapRGBA(Temp->format, 0xFF, 0xFF, 0xFF, 0xFF));

  this->Tx = SDL_CreateTextureFromSurface(INrenderer, Temp);

  if (NULL == this->Tx)
  {
    SDL_Log("coULD NOT construct the texture");
    return success;
  }
  else
  {
    this->mWidth = Temp->w;
    this->mHeight = Temp->h;
    std::cout << " Image Dimensions : ";
    std::cout << mWidth << "," << mHeight << "\n";
  }
  SDL_FreeSurface(Temp);
  success = true;
  return success;
}

bool LTexture::LoadAndConvert(const char* FilePath, SDL_Renderer*& INrenderer,
                              SDL_Surface* p_DestSurface)
{
  bool success = true;
  if (Tx != nullptr)
  { // delete old Texture
    SDL_DestroyTexture(Tx);
  }

  // load and check width and heihgt
  SDL_Surface* temp = IMG_Load(FilePath);
  std::cout << FilePath << std::endl;
  if (temp == NULL)
  {
    success = false;
    SDL_Log("Oopsies Your Image Could not be loaded", IMG_GetError());
    std::cin.get();
    return success;
  }
  SDL_SetColorKey(temp, SDL_TRUE, SDL_MapRGB(temp->format, 0xFF, 0xFF, 0xFF));
  // ^ color key white;
  SDL_Surface* optimized = NULL;

  if (p_DestSurface != NULL)
  {
    optimized = SDL_ConvertSurface(temp, p_DestSurface->format, 0);
  }
  else
  {
    SDL_Log("Surface to convert to could not be found");
  }

  this->Tx = SDL_CreateTextureFromSurface(INrenderer, optimized);

  if (Tx == NULL)
  {
    success = false;
    SDL_Log("Oopsies Your Texture Could Not be Created", SDL_GetError());
    std::cin.get();
  }
  else
  {
    this->mWidth = temp->w;
    this->mHeight = temp->h;
    std::cout << " Image Dimensions : ";
    std::cout << mWidth << "," << mHeight << "\n";
  }
  SDL_FreeSurface(temp);
  SDL_FreeSurface(optimized);
  return success;
}

void LTexture::Render(int x, int y, SDL_Rect* clip,
                      SDL_Renderer* INrenderer) // LTexture render requires a clip : where u want to
                                                // clip the image data from;
// dstrect : where u want to render the clipped image data on screen ;
{
  SDL_Rect rect{x, y, mWidth, mHeight};
  if (clip != NULL)
  {
    rect.w = clip->w;
    rect.h = clip->h;
  }
  SDL_RenderCopy(INrenderer, this->Tx, clip, &rect);
}

void LTexture::RenderQuad(const SDL_FRect* DestRect, SDL_Renderer* INrenderer,
                          SDL_RendererFlip p_renderflip)
{
  SDL_RenderCopyExF(INrenderer, this->Tx, NULL, DestRect, 0.0f, NULL, p_renderflip);
}

bool LTexture::LoadFromText(const char* p_Text, SDL_Renderer* p_renderer, TTF_Font* p_font)
{
  bool success = true;
  SDL_Surface* temp = nullptr;
  temp = TTF_RenderUTF8_Solid(p_font, p_Text, {0, 0, 0});
  if (!temp)
  {
    printf("%s", TTF_GetError());
    success = false;
  }
  else
  {
    Tx = SDL_CreateTextureFromSurface(p_renderer, temp);
    SDL_SetTextureBlendMode(Tx, SDL_BLENDMODE_BLEND);
    mWidth = temp->w;
    mHeight = temp->h;
    std::cout << mWidth << "," << mHeight << "\n";
    if (!Tx)
    {
      SDL_Log("ERROR : %s", TTF_GetError());
      success = false;
    }
  }
  if (Tx != nullptr)
  {
    SDL_FreeSurface(temp);
  }
  return success;
}
void LogQuad(SDL_Rect* Rect)
{
  std::cout << Rect->x << "," << Rect->y << "," << Rect->w << "," << Rect->h << ",\n";
}