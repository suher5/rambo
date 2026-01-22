#pragma once

#include "TBallStruct.h"
#define _USE_MATH_DEFINES
#include <math.h>

#define WIDTH 1280
#define HEIGHT 780

TBall* NewObject(TBall** mas, int* masCnt);

void AddBullet(TBall* player, TBall** mas, int* masCnt, int multx, int multy, int* kills);

void AddEnemy(float pos1, float pos2, TBall** mas, int* masCnt);

void GenNewEnemy(TBall* player, TBall** mas, int* masCnt, int* kills);

void DelObjects(TBall** mas, int* masCnt);