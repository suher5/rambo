#include "drawingsOglWin.h"
#include <stdlib.h>

void DrawCircle(int cnt) {
    float x, y;
    float da = M_PI * 2 / cnt;
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0, 0);
    for (int i = 0; i <= cnt; i++) {
        x = sin(da * i);
        y = cos(da * i);
        glVertex2f(x, y);

    }
    glEnd();
}

void DrawSquare() {
    glBegin(GL_TRIANGLE_FAN);
    glPushMatrix();

    glVertex2f(0.3, 0.3); glVertex2f(0.3, -0.3);
    glVertex2f(-0.3, -0.3); glVertex2f(-0.3, 0.3);
    glPopMatrix();
    glEnd();
}

void DrawBackgroud(int* kills) {
        glClearColor(0.7f, 1.0, 0.7, 0.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        float tetha = 0;
        float mult = 1;
        for (int i = -3; i < 4; i++) {
            for (int j = -3; j < 4; j++) {
                tetha += 2;
                mult = 1 + sin(tetha) / 10;
                glPushMatrix();
                glTranslatef(0.5 * i, 0.5 * j, 0);
                glScalef(0.5, 0.5, 0.5);
                glRotatef(tetha, 0, 0, 1);
                glColor3f(0.8 * mult, 0.3 * mult, 0.5 * mult);
                DrawSquare();
                glPopMatrix();
            }
        }


}


void Line(float x1, float y1, float x2, float y2, int width) {
    glLineWidth(width);
    glBegin(GL_LINES);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glEnd();
}

void ShowDigit(int a) {

    glLineWidth(5);
    glColor3f(0, 1, 0);

    if ((a != 1) && (a != 4)) Line(0.3, 0.85, 0.7, 0.85, 5);
    if ((a != 0) && (a != 1) && (a != 7)) Line(0.3, 0.5, 0.7, 0.5, 5);
    if ((a != 1) && (a != 4) && (a != 7)) Line(0.3, 0.15, 0.7, 0.15, 5);
    if ((a != 5) && (a != 6)) Line(0.7, 0.5, 0.7, 0.85, 5);
    if ((a != 2)) Line(0.7, 0.5, 0.7, 0.15, 5);
    if ((a != 1) && (a != 2) && (a != 3) && (a != 7)) Line(0.3, 0.5, 0.3, 0.85, 5);
    if ((a == 0) || (a == 2) || (a == 6) || (a == 8)) Line(0.3, 0.5, 0.3, 0.15, 5);

}

void ShowNumber(int a) {
    if (a < 10) {
        ShowDigit(a);
    }
    else if (a < 100) {
        for (int i = 0; i < 2; i++) {
            glPushMatrix();
            glTranslatef(0.7 * (1 - i), 0, 0);
            ShowDigit(a % (int)pow(10, i + 1) / pow(10, i));//
            glPopMatrix();
        }
    }
    else if (a < 1000) {
        for (int i = 0; i < 3; i++) {
            glPushMatrix();
            glTranslatef(0.7 * (2 - i), 0, 0);
            ShowDigit(a % (int)pow(10, i + 1) / pow(10, i));//
            glPopMatrix();
        }
    }
    else {
        for (int i = 0; i < 3; i++) {
            glPushMatrix();
            glTranslatef(1 * i, 0, 0);
            ShowDigit(9);
            glPopMatrix();
        }
    }
}

void changeAtr(void drawfunk(int a), float x, float y, float scalex, float scaley, int a, float angle) {
    glPushMatrix();
    glTranslatef(x, y, 0);
    glScalef(scalex, scaley, 1);
    glRotatef(angle, 0, 0, 1);
    drawfunk(a);
    glPopMatrix();
}

void drawA(int width) {
    glColor3f(1, 0, 0);
    Line(-1, -1, 0, 1, width);
    Line(1, -1, 0, 1, width);
    Line(0.5, 0, -0.5, 0, width);
}

void drawW(int width) {
    glColor3f(1, 0, 0);
    Line(-1, 1, -0.5, -1, width);
    Line(-0.5, -1, 0, 1, width);
    Line(0, 1, 0.5, -1, width);
    Line(1, 1, 0.5, -1, width);
}

void drawS(int width) {
    glColor3f(1, 0, 0);
    Line(1, 1, -1, 1, width);
    Line(-1, 1, -1, 0, width);
    Line(-1, 0, 1, 0, width);
    Line(1, 0, 1, -1, width);
    Line(1, -1, -1, -1, width);
}
void drawD(int width) {
    glColor3f(1, 0, 0);
    Line(-1, 1, -1, -1, width);
    Line(-1, -1, 1, -0.8, width);
    Line(1, -0.8, 1, 0.8, width);
    Line(1, 0.8, -1, 1, width);
}

void drawArrow(int width) {
    glColor3f(1, 0, 0);
    Line(0, -1, 0, 1, width);
    Line(0, 1, 0.3, 0, width);
    Line(0, 1, -0.3, 0, width);

}