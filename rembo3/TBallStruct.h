#pragma once
#include <math.h>
#include <windows.h>

typedef struct TBall {
    float x, y; 
    float dx, dy; 
    float speed;
    float r; 
    char type; 
    BOOL del; 
    float range;
    float charge; 

}TBall;

void TInit(TBall* obj, float x, float y, float dx, float dy, float r, char type, int range, float speed);

BOOL ObjectCollision(TBall* a1, TBall* a2);

void SetDestPoint(TBall* obj, TBall* player);

void PlayerControl(TBall* player, int* kills);

void GenNewEnemy(TBall* player, TBall** mas, int* masCnt, int* kills);