
#include <time.h>

#include "drawingsOglWin.h"
#include "TBallStruct.h"
#include "TBallGenerate.h"
#include "WindowOGL.h"
#include "windows.h"

#define WIDTH 1920
#define HEIGHT 1080



void Game_init(TBall* obj, BOOL* gamestatus, int* mascount, TBall** mas, int* killcounter) {

    *gamestatus = FALSE;
    *mascount = 0;
    *mas = realloc(*mas, 0);
    *killcounter = 0;

    TInit(obj, 0, 0, 0, 0, 0.07, 'p', 1, 1);
}

void TBall_move(TBall* obj, TBall* player, TBall** mas, int* masCnt, BOOL* gamestatus, int* killcounter) {
    if (obj->type == 'e') {
        if (rand() % 25 == 0) {
            SetDestPoint(obj, player);
        }
        if (ObjectCollision(obj, player)) {
            *gamestatus = TRUE;
        }
    }
    if (obj->type == 'u') {
        if (rand() % 30 == 0) {

            TBall* point = (TBall*)malloc(sizeof(TBall));
            float rndx = ((float)(rand() % 20) / 10) * 1.5 - 1.5;
            float rndy = ((float)(rand() % 20) / 10) * 0.8 - 0.8;
            TInit(point, rndx, rndy, 0, 0, 0, 'q', 0, 0);

            SetDestPoint(obj, point);
        }
        if (ObjectCollision(obj, player)) {
            *gamestatus = TRUE;
        }
    }



    if (obj->type == 'b') {
        obj->range = (obj->range) - fabs(obj->dx);
        obj->range = (obj->range) - fabs(obj->dy);

        if (obj->range < 0)
        {
            obj->del = TRUE;
        }
        for (int i = 0; i < *masCnt; i++)
            if ((((*mas) + i)->type == 'e' || ((*mas) + i)->type == 'u') &&
                (ObjectCollision(obj, (*mas) + i)))
            {
                if (((*mas) + i)->range - 1 > 0) {
                    ((*mas) + i)->range -= 1;
                }
                else {
                    ((*mas) + i)->del = TRUE;
                    *killcounter += 1;
                }
                obj->del = TRUE;
            }
    }
    obj->x += obj->dx;
    obj->y += obj->dy;
}

void TBall_show(TBall obj) {
    glPushMatrix();
    glTranslatef(obj.x, obj.y, 0);
    glScalef(obj.r, obj.r, 1);
    DrawCircle(20);
    glPopMatrix();
}

void Game_Show(TBall obj, TBall* mas, int* masCnt) {


    glColor3f(0.5, 0, 0.3);
    TBall_show(obj);

    for (int i = 0; i < *masCnt; i++) {
        if (mas[i].type == 'e') {
            float color = mas[i].range * 0.2;
            glColor3f(color, 0, 0);
        }

        if (mas[i].type == 'b') glColor3f(0, 0, 0.5);
        TBall_show(mas[i]);
    }

}


void Main_Move(TBall* player, BOOL* gamestatus, int* masCnt, TBall** mas, int* killcounter) {
    MSG msg;



    if (*gamestatus) {
        Game_init(player, gamestatus, masCnt, mas, killcounter);
    }

    PlayerControl(player, killcounter);

    if (GetKeyState(VK_RIGHT) < 0) AddBullet(player, mas, masCnt, 1, 0, killcounter);
    if (GetKeyState(VK_LEFT) < 0) AddBullet(player, mas, masCnt, -1, 0, killcounter);
    if (GetKeyState(VK_UP) < 0) AddBullet(player, mas, masCnt, 0, 1, killcounter);
    if (GetKeyState(VK_DOWN) < 0) AddBullet(player, mas, masCnt, 0, -1, killcounter);
    if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) {
    }

    TBall_move(player, NULL, NULL, NULL, NULL, killcounter);

    for (int i = 0; i < *masCnt; i++) {
        TBall_move((*mas) + i, player, mas, masCnt, gamestatus, killcounter);
    }
     
    GenNewEnemy(player, mas, masCnt, killcounter);
    DelObjects(mas, masCnt);

}

void Shoot(TBall* player, BOOL* gamestatus, int* masCnt, TBall** mas, int* killcounter) {
    AddBullet(player, mas, masCnt, 1, 0, killcounter);
}

void CheckOutFoBounce(TBall* player, BOOL* gamestatus) {
    if (fabs(player->x) > 1.8 || fabs(player->y) > 1.1) *gamestatus = TRUE;
}

void Menu(BOOL* menustatus) {
    changeAtr(drawW, -0.3 * 3 - 0.2, 0.3, 0.1, 0.2, 5, 0);
    changeAtr(drawA, -0.3 * 2 - 0.2, 0.3, 0.1, 0.2, 5, 0);
    changeAtr(drawS, -0.3 * 1 - 0.2, 0.3, 0.1, 0.2, 5, 0);
    changeAtr(drawD, -0.3 * 0 - 0.2, 0.3, 0.1, 0.2, 5, 0);
    for (int i = 0; i < 4; i++) {
        changeAtr(drawArrow, 0.3 * i + 0.2, 0.3, 0.2, 0.2, 5, 90 * i);
    }

    if (GetKeyState('W') < 0) *menustatus = FALSE;
    if (GetKeyState('S') < 0) *menustatus = FALSE;
    if (GetKeyState('A') < 0) *menustatus = FALSE;
    if (GetKeyState('D') < 0) *menustatus = FALSE;
}

int WINAPI WinMain(HINSTANCE hInstance,
    HINSTANCE hPrevInstance,
    LPSTR lpCmdLine,
    int nCmdShow)
{
    WNDCLASSEX wcex;
    HWND hwnd;
    HDC hDC;
    HGLRC hRC;
    MSG msg;
    BOOL bQuit = FALSE;

    {
        /* register window class */
        wcex.cbSize = sizeof(WNDCLASSEX);
        wcex.style = CS_OWNDC;
        wcex.lpfnWndProc = WindowProc;
        wcex.cbClsExtra = 0;
        wcex.cbWndExtra = 0;
        wcex.hInstance = hInstance;
        wcex.hIcon = LoadIcon(NULL, IDI_APPLICATION);
        wcex.hCursor = LoadCursor(NULL, IDC_ARROW);
        wcex.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
        wcex.lpszMenuName = NULL;
        wcex.lpszClassName = "GLSample";
        wcex.hIconSm = LoadIcon(NULL, IDI_APPLICATION);;


        if (!RegisterClassEx(&wcex))
            return 0;

        /* create main window */
        hwnd = CreateWindowEx(0,
            "GLSample",
            "OpenGL Sample",
            WS_OVERLAPPEDWINDOW,
            CW_USEDEFAULT,
            CW_USEDEFAULT,
            WIDTH,
            HEIGHT,
            NULL,
            NULL,
            hInstance,
            NULL);
    }

    ShowWindow(hwnd, nCmdShow);

    
    EnableOpenGL(hwnd, &hDC, &hRC);

    ////////////////////////////////////////////////////////////////////

    ////////////////////////////////////////////////////////////////////

    BOOL* gamestatus = (BOOL*)malloc(sizeof(BOOL));
    *gamestatus = FALSE;

    BOOL* menustatus = (BOOL*)malloc(sizeof(BOOL));
    *menustatus = TRUE;

    TBall* player = (TBall*)malloc(sizeof(TBall));

    int* masCnt = (int*)malloc(sizeof(int));
    *masCnt = 0;

    TBall* mas = NULL;

    int* killcounter = (int*)malloc(sizeof(int));
    *killcounter = 1;

    float koef = (float)WIDTH / HEIGHT;
    glScalef(1 / koef, 1, 1);

    srand(time(NULL));

    Game_init(player, gamestatus, masCnt, &mas, killcounter);

    ////////////////////////////////////////////////////////////////////

    ////////////////////////////////////////////////////////////////////

    while (!bQuit)
    {
        if (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
        {
            if (msg.message == WM_LBUTTONDOWN) {
                Shoot(player, gamestatus, masCnt, &mas, killcounter);
            }

            
            if (msg.message == WM_QUIT)
            {
                free(player);
                free(mas);
                free(gamestatus);
                free(menustatus);
                free(masCnt);
                free(killcounter);
                bQuit = TRUE;
            }
            else
            {
                TranslateMessage(&msg);
                DispatchMessage(&msg);
            }
        }
        else
        {

            if (*menustatus) {
                DrawBackgroud(killcounter);
                Menu(menustatus);
            }
            else
            {
                CheckOutFoBounce(player, gamestatus);
                Main_Move(player, gamestatus, masCnt, &mas, killcounter);
                DrawBackgroud(killcounter);
                Game_Show(*player, mas, masCnt);
                changeAtr(ShowNumber, -koef + 0.05, 0.8, 0.2, 0.2, *killcounter, 0);
            }

            SwapBuffers(hDC);
            Sleep(10);
        }
    }

    
    DisableOpenGL(hwnd, hDC, hRC);

    
    DestroyWindow(hwnd);
    

    return msg.wParam;

}

