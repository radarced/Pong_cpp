#ifndef SCOREMGR_H
#define SCOREMGR_H

enum TEAM
{
  TEAM_RED,
  TEAM_BLUE
};

class ScoreManager
{

public:
  // TODO : when adding file manager do add parameters to the constructor and also take note of high
  // score
  ScoreManager() : bluescore(0), redscore(0), bluewon(0), redwon(0) {};

  void ResetScore()
  {
    bluescore = 0;
    redscore = 0;
  };
  void IncrementScore(TEAM p_Team);
  void IncrementWin(TEAM p_Team);
  bool TeamWin(TEAM p_Team);

public:
  unsigned int GetBlueScore()
  {
    return bluescore;
  }
  unsigned int GetRedScore()
  {
    return redscore;
  }
  unsigned int GetBlueWin()
  {
    return bluewon;
  }
  unsigned int GetRedWin()
  {
    return redwon;
  }

private:
  unsigned int bluescore;
  unsigned int redscore;
  unsigned int bluewon; // number of times blue won
  unsigned int redwon;  // number of times red won
};

#endif