#include "../include/FontManager.h"

bool FontManager::LoadAll()
{
  bool success = true;
  TTF_Font* temp = TTF_OpenFont("./assets/lazy.ttf", 28);
  if (temp == NULL)
  { // couldnt load font
    printf("TTF Error font couldnot be loaded %s", TTF_GetError());
    success = false;
  }
  else
  {
    Fonts["lazy"] = temp;
    TTF_SetFontHinting(temp, TTF_HINTING_NORMAL);
  }
  // temp gets destroyed cuz its a stack and the memory to the heap is still there;
  return success;
}

void FontManager::DeleteAll()
{
  TTF_CloseFont(Fonts["lazy"]);
}

TTF_Font* FontManager::GetFontById(const char* p_filepath)
{
  if (Fonts.find(p_filepath) != Fonts.end())
  { // means it found it
    return Fonts[p_filepath];
  }
  else
  {
    printf("Could not find your font %s", TTF_GetError());
  }
  return nullptr;
}