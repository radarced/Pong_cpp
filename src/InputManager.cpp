#include "../include/InputManager.h"
#include <SDL.h>

void InputManager::Input(SDL_Event* e)
{
  if (e->type == SDL_KEYDOWN)
  {
    switch (e->key.keysym.sym)
    {
    case SDLK_w:
      playerinput.RedUp = true;
      break;
    case SDLK_s:
      playerinput.RedDown = true;
      break;
    case SDLK_UP:
      playerinput.BlueUp = true;
      break;
    case SDLK_DOWN:
      playerinput.BlueDown = true;
      break;
    default:
      break;
    }
  }
  else if (e->type == SDL_KEYUP)
  {
    switch (e->key.keysym.sym)
    {
    case SDLK_w:
      playerinput.RedUp = false;
      break;
    case SDLK_s:
      playerinput.RedDown = false;
      break;
    case SDLK_UP:
      playerinput.BlueUp = false;
      break;
    case SDLK_DOWN:
      playerinput.BlueDown = false;
      break;
    default:
      break;
    }
  }
}

void InputManager::ResetInput()
{
  this->playerinput.BlueDown = false;
  this->playerinput.BlueUp = false;
  this->playerinput.RedUp = false;
  this->playerinput.RedDown = false;
}