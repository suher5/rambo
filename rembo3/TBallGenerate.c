#include "TBallGenerate.h"
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 1920
#define HEIGHT 1080

TBall* NewObject(TBall** mas, int* masCnt) {
    (*masCnt)++;
    *mas = (TBall*)realloc(*mas, sizeof(**mas) * (*masCnt));
    return (*mas) + (*masCnt) - 1;
}

void AddBullet(TBall* player, TBall** mas, int* masCnt, int multx, int multy, int* kills) {
    POINT cur;
    GetCursorPos(&cur);
    TBall* point = (TBall*)malloc(sizeof(TBall));
    float w = WIDTH;
    float h = HEIGHT;

    float rndx = ((float)cur.x);
    float rndy = ((float)cur.y);

    float x0 = -1.8;
    float y0 = 1.1;
    float x1 = 1.8;
    float y1 = -1.1;

    float u = rndx / w * (x1 - x0) + x0;

    
    float v = rndy / h * (y1 - y0) + y0;
    


    TInit(point, u, v, 0, 0, 0, 'q', 0, 0);


    if (player->charge >= 1) {
        player->charge = 0;

        if (*kills < 5) {
            TBall* obj = NewObject(mas, masCnt);
            TInit(obj, player->x, player->y, 0.01 * multx, 0.01 * multy, 0.03, 'b', 1, 1);


            SetDestPoint(obj, point);
        }
        else if (*kills < 25) {
            for (int i = -1; i < 2; i += 2) {
                TBall* obj = NewObject(mas, masCnt);
                TInit(obj, player->x + i * 0.05 * multy, player->y + i * 0.05 * multx, 0.01 * multx, 0.01 * multy, 0.03, 'b', 1, 1);
                SetDestPoint(obj, point);
            }
        }
        else if (*kills < 50) {
            for (int i = -1; i < 2; i++) {
                TBall* obj = NewObject(mas, masCnt);
                TInit(obj, player->x + i * 0.05 * multy, player->y + i * 0.05 * multx, 0.01 * multx, 0.01 * multy, 0.03, 'b', 1, 1);
                SetDestPoint(obj, point);
            }
        }
        else {
            for (int i = -1; i < 2; i++) {
                TBall* obj = NewObject(mas, masCnt);
                TInit(obj, player->x + i * 0.05 * multy, player->y + i * 0.05 * multx, 0.01 * multx, 0.01 * multy, 0.03, 'b', 1, 1);
                SetDestPoint(obj, point);
            }
            for (int i = -1; i < 2; i += 2) {
                TBall* obj = NewObject(mas, masCnt);
                TInit(obj, player->x + i * 0.05 * multy, player->y + i * 0.05 * multx, 0.01 * (multx + multy * i), 0.01 * (multy + multx * i), 0.03, 'b', 1, 1);
                SetDestPoint(obj, point);
            }
        }
    }

}

void AddEnemy(float pos1, float pos2, TBall** mas, int* masCnt, int hp) {
    TInit(NewObject(mas, masCnt), pos1, pos2, 0, 0, 0.05, 'e', hp, 0.0015);
}

void AddUnique(float pos1, float pos2, TBall** mas, int* masCnt, int hp, float r, float speed) {
    TInit(NewObject(mas, masCnt), pos1, pos2, 0, 0, r, 'u', hp, speed);
}

void GenNewEnemy(TBall* player, TBall** mas, int* masCnt, int* kills) {
    static int flag = 1;
    static int ukills = 0;


    if (*kills == 0) flag = 1;
    if (flag == 1) {
        if (rand() % 50 == 0) {
            int j = rand() % 4;
            int i = rand() % 5;
            float mult = ((float)(rand() % 100) / 50) - 1;
            float koef = (float)WIDTH / HEIGHT;
            switch (j) {
            case 0: AddEnemy(koef * mult, 1.1, mas, masCnt, i);
                break;
            case 1: AddEnemy(koef * mult, -1.1, mas, masCnt, i);
                break;
            case 2: AddEnemy(koef * 1.1, mult, mas, masCnt, i);
                break;
            case 3: AddEnemy(-koef * 1.1, mult, mas, masCnt, i);
                break;
            }
        }
        if (rand() % 1000 == 0) { 
            int count = 72;
            float theta = 2 * M_PI / count;
            for (int i = 0; i < count + 1; i++) {
                AddEnemy(2 * cos(theta * i), 2 * sin(theta * i), mas, masCnt, 1);
            }

        }
    }
    if (*kills == 100 && flag == 1) {
        flag = 0;
        AddUnique(3, 0, mas, masCnt, 300, 0.4, 0.017);
        ukills += (*kills);
    }
    if ((flag == 0) && ((*kills) - ukills) == 1) {
        flag = 2;
    }
    if (flag == 2) {
        if (rand() % 50 == 0) {
            int j = rand() % 4;
            int i = rand() % 5;
            float mult = ((float)(rand() % 100) / 50) - 1;
            float koef = (float)WIDTH / HEIGHT;
            switch (j) {
            case 0: AddUnique(koef * mult, 1.1, mas, masCnt, i * j + 1, 0.03 * j + 0.01, 0.005 + j * 0);
                break;
            case 1: AddUnique(koef * mult, -1.1, mas, masCnt, i * j + 1, 0.03 * j + 0.01, 0.005 + j * 0);
                break;
            case 2: AddUnique(koef * 1.1, mult, mas, masCnt, i * j + 1, 0.03 * j + 0.01, 0.005 + j * 0);
                break;
            case 3: AddUnique(-koef * 1.1, mult, mas, masCnt, i * j + 1, 0.03 * j + 0.01, 0.005 + j * 0);
                break;
            }
        }
    }



}

void DelObjects(TBall** mas, int* masCnt) {
    int i = 0;
    while (i < (*masCnt)) {
        if (((*mas) + i)->del) {
            (*masCnt)--;
            (*mas)[i] = (*mas)[(*masCnt)];

            (*mas) = realloc((*mas), sizeof(**mas) * (*masCnt));
        }
        else i++;
    }

}
