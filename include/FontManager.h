#ifndef FNTMGR_H
#define FNTMGR_H
#include <unordered_map>
#include <string>
#include <SDL_ttf.h>

class FontManager
{ // load fonts and pass them as references to other managers , also deletes them
public:
  FontManager() = default;
  bool LoadAll();
  void DeleteAll();
  TTF_Font* GetFontById(const char*);

private:
  std::unordered_map<std::string, TTF_Font*> Fonts;
};

#endif