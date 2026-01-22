#include "TBallStruct.h"


void TInit(TBall* obj, float x, float y, float dx, float dy, float r, char type, int range, float speed) {
    obj->y = y;     
    obj->x = x;     
    obj->dx = dx;   
    obj->dy = dy;   
    obj->r = r;     
    obj->type = type;
    obj->del = FALSE;
    obj->range = range;
    obj->charge = 1;
    obj->speed = speed;
}

void SetDestPoint(TBall* obj, TBall* player) {
    float EnemySpeed = obj->speed;
    float length = sqrt((obj->x - player->x) * (obj->x - player->x) + (obj->y - player->y) * (obj->y - player->y));
    if (obj->type == 'b'){
        obj->dy = -((obj->y - player->y) / (length)) * EnemySpeed/100;
        obj->dx = -((obj->x - player->x) / (length)) * EnemySpeed/100;
    }
    else {
        obj->dy = -((obj->y - player->y) / (length)) * EnemySpeed;
        obj->dx = -((obj->x - player->x) / (length)) * EnemySpeed;
    }

}

BOOL ObjectCollision(TBall* a1, TBall* a2) {
    return ((a1->x + a1->r) > a2->x) && ((a2->x + a2->r) > a1->x) && ((a1->y + a1->r) > a2->y) && ((a2->y + a2->r) > a1->y);
}

void PlayerControl(TBall* player, int* kills) {
    static float chargemult = 1;
    static float speedmult = 1;

    switch (*kills) {
    case(2):
    {
        chargemult = 2;
        speedmult = 1.2;
        player->range = 2;
        break;
    }
    case(10): {
        chargemult = 5;
        speedmult = 1.4;
        break;
    }
    case(15): {
        chargemult = 10;
        speedmult = 1.5;
        break;
    }
    case(25): {
        chargemult = 10;
        speedmult = 1.6;
        break;
    }
    case(50): {
        chargemult = 10;
        speedmult = 1.7;
        break;
    }
    }

    float PlayerSpeed = 0.01;
    player->dx = 0;
    player->dy = 0;
    if (GetKeyState('W') < 0) player->dy = PlayerSpeed * speedmult;
    if (GetKeyState('S') < 0) player->dy = -PlayerSpeed * speedmult;
    if (GetKeyState('D') < 0) player->dx = PlayerSpeed * speedmult;
    if (GetKeyState('A') < 0) player->dx = -PlayerSpeed * speedmult;
    if ((player->dx != 0) && (player->dy != 0)) {
        player->dx = player->dx * 0.7;
        player->dy = player->dy * 0.7;
    }
    player->charge += PlayerSpeed * chargemult;
    if (player->charge > 1) player->charge = 1;

}