#include "../include/ScoreManager.h"
#include "../include/gAMEprops.h"
#include <iostream>

bool ScoreManager::TeamWin(TEAM p_Team)
{
  bool Won = false;
  switch (p_Team)
  {
  case TEAM_BLUE:
    if (bluescore >= MAXSCORE)
    {
      std::cout << "BLUE WON!" << std::endl;
      Won = true;
      bluewon++;
    }
    break;
  case TEAM_RED:
    if (redscore >= MAXSCORE)
    {
      std::cout << "RED WON!" << std::endl;
      Won = true;
      redwon++;
    }
    break;
  default:
    std::cout << "What in tarnation?" << std::endl;
    break;
  }
  return Won;
}

void ScoreManager::IncrementScore(TEAM p_Team)
{
  switch (p_Team)
  {
  case TEAM_RED:
    this->redscore++;
    break;
  case TEAM_BLUE:
    this->bluescore++;
    break;
  default:
    // what in tarnation are u doing?
    break;
  }
}

void ScoreManager::IncrementWin(TEAM p_Team)
{
  switch (p_Team)
  {
  case TEAM_RED:
    this->redwon++;
    break;
  case TEAM_BLUE:
    this->bluewon++;
    break;
  default:
    // what in tarnation are u doing?
    break;
  }
}