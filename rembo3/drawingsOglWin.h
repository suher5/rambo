#pragma once

#include <windows.h>
#include <gl/gl.h>
#define _USE_MATH_DEFINES
#include <math.h>

#pragma comment (lib,"opengl32")


void DrawCircle(int cnt);

void DrawSquare();

void DrawBackgroud(int* kills);

void Line(float x1, float y1, float x2, float y2, int width);

void ShowDigit(int a);

void ShowNumber(int a);

void changeAtr(void drawfunk(int a), float x, float y, float scalex, float scaley, int a, float angle);

void drawA(int width);

void drawW(int width);

void drawS(int width);

void drawD(int width);

void drawArrow(int width);