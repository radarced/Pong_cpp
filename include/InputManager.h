#ifndef INPUTMGR_H
#define INPUTMGR_H

union SDL_Event;

struct PlayerInput
{

  bool BlueUp = 0;
  bool RedUp = 0;
  bool BlueDown = 0;
  bool RedDown = 0;
};

class InputManager
{

public:
  void Input(SDL_Event* e);
  void ResetInput();

public:
  PlayerInput playerinput;
};

#endif