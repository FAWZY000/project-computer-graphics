#include <iostream>
#include <vector>
#include <string>
#include <GL/freeglut.h>

using namespace std;

struct Point {
    float x, y;
};

struct Shape {
    int type;
    vector<Point> pts;
    float r, g, b;
    float size;
    int polyMode;
};

const int WIN_W = 900;
const int WIN_H = 600;
const int SIDEBAR_W = 190;

vector<Shape> shapes;
vector<Point> tempPoints;
int currentTool = 3;
float curR = 0.2f, curG = 0.6f, curB = 1.0f;
float curSize = 4.0f;
int curPolyMode = GL_FILL;

void drawText(float x, float y, const string& text) {
    glRasterPos2f(x, y);
    for (char c : text) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_12, c);
    }
}

void drawButton(float x, float y, float w, float h, const string& label, bool active) {
    if (active)
        glColor3f(0.45f, 0.25f, 0.85f);
    else
        glColor3f(0.22f, 0.22f, 0.28f);

    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glRectf(x, y, x + w, y + h);

    glColor3f(0.7f, 0.7f, 0.8f);
    glLineWidth(1.5f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(x, y);
    glVertex2f(x + w, y);
    glVertex2f(x + w, y + h);
    glVertex2f(x, y + h);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f);
    drawText(x + 15, y + h / 2 - 4, label);
}

void drawSidebar() {
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    glColor3f(0.13f, 0.13f, 0.17f);
    glRectf(0, 0, SIDEBAR_W, WIN_H);

    glColor3f(0.4f, 0.4f, 0.5f);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    glVertex2f(SIDEBAR_W, 0);
    glVertex2f(SIDEBAR_W, WIN_H);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f);
    drawText(20, 570, "2D GRAPHICS STUDIO");

    drawButton(20, 520, 150, 32, "1. Point (1 click)", currentTool == 1);
    drawButton(20, 480, 150, 32, "2. Line (2 clicks)", currentTool == 2);
    drawButton(20, 440, 150, 32, "3. Triangle (3 clicks)", currentTool == 3);
    drawButton(20, 400, 150, 32, "4. Quad (4 clicks)", currentTool == 4);

    glColor3f(0.8f, 0.8f, 0.9f);
    drawText(20, 372, "Colors:");
    float palette[5][3] = {
        { 1.0f, 0.2f, 0.2f },
        { 0.2f, 0.9f, 0.3f },
        { 0.2f, 0.6f, 1.0f },
        { 1.0f, 0.85f, 0.1f },
        { 0.9f, 0.2f, 0.9f }
    };

    for (int i = 0; i < 5; i++) {
        float bx = 20 + i * 31;
        float by = 335;
        glColor3f(palette[i][0], palette[i][1], palette[i][2]);
        glRectf(bx, by, bx + 25, by + 25);

        if (curR == palette[i][0] && curG == palette[i][1] && curB == palette[i][2]) {
            glColor3f(1, 1, 1);
            glLineWidth(2.0f);
            glBegin(GL_LINE_LOOP);
            glVertex2f(bx, by);
            glVertex2f(bx + 25, by);
            glVertex2f(bx + 25, by + 25);
            glVertex2f(bx, by + 25);
            glEnd();
        }
    }

    drawButton(20, 285, 150, 32, curPolyMode == GL_FILL ? "Mode: FILL" : "Mode: WIREFRAME", false);
    drawButton(20, 240, 70, 32, "Size +", false);
    drawButton(100, 240, 70, 32, "Size -", false);
    drawButton(20, 185, 150, 32, "Undo Last", false);
    drawButton(20, 135, 150, 32, "Clear Canvas", false);

    glColor3f(0.7f, 0.7f, 0.8f);
    drawText(20, 65, "Click canvas to place");
    drawText(20, 48, "vertices for shape.");
}

void display() {
    glClearColor(0.96f, 0.96f, 0.98f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    for (const auto& s : shapes) {
        glColor3f(s.r, s.g, s.b);
        glPointSize(s.size + 4);
        glLineWidth(s.size);
        glPolygonMode(GL_FRONT_AND_BACK, s.polyMode);

        if (s.type == 1) glBegin(GL_POINTS);
        else if (s.type == 2) glBegin(GL_LINES);
        else if (s.type == 3) glBegin(GL_TRIANGLES);
        else if (s.type == 4) glBegin(GL_QUADS);

        for (const auto& p : s.pts) {
            glVertex2f(p.x, p.y);
        }
        glEnd();
    }

    if (!tempPoints.empty()) {
        glColor3f(curR, curG, curB);
        glPointSize(7.0f);
        glBegin(GL_POINTS);
        for (const auto& p : tempPoints) {
            glVertex2f(p.x, p.y);
        }
        glEnd();
    }

    drawSidebar();

    glFlush();
}

void mouse(int button, int state, int x, int y) {
    if (button != GLUT_LEFT_BUTTON || state != GLUT_DOWN) return;

    float glX = (float)x;
    float glY = (float)(WIN_H - y);

    if (glX <= SIDEBAR_W) {
        tempPoints.clear();

        if (glX >= 20 && glX <= 170) {
            if (glY >= 520 && glY <= 552) currentTool = 1;
            else if (glY >= 480 && glY <= 512) currentTool = 2;
            else if (glY >= 440 && glY <= 472) currentTool = 3;
            else if (glY >= 400 && glY <= 432) currentTool = 4;
            else if (glY >= 285 && glY <= 317)
                curPolyMode = (curPolyMode == GL_FILL) ? GL_LINE : GL_FILL;
            else if (glY >= 185 && glY <= 217 && !shapes.empty())
                shapes.pop_back();
            else if (glY >= 135 && glY <= 167)
                shapes.clear();
        }

        if (glY >= 240 && glY <= 272) {
            if (glX >= 20 && glX <= 90 && curSize < 15.0f) curSize += 2.0f;
            else if (glX >= 100 && glX <= 170 && curSize > 2.0f) curSize -= 2.0f;
        }

        float palette[5][3] = {
            { 1.0f, 0.2f, 0.2f },
            { 0.2f, 0.9f, 0.3f },
            { 0.2f, 0.6f, 1.0f },
            { 1.0f, 0.85f, 0.1f },
            { 0.9f, 0.2f, 0.9f }
        };
        if (glY >= 335 && glY <= 360) {
            for (int i = 0; i < 5; i++) {
                float bx = 20 + i * 31;
                if (glX >= bx && glX <= bx + 25) {
                    curR = palette[i][0];
                    curG = palette[i][1];
                    curB = palette[i][2];
                }
            }
        }
    }
    else {
        tempPoints.push_back({ glX, glY });

        if ((int)tempPoints.size() == currentTool) {
            Shape s;
            s.type = currentTool;
            s.pts = tempPoints;
            s.r = curR; s.g = curG; s.b = curB;
            s.size = curSize;
            s.polyMode = curPolyMode;

            shapes.push_back(s);
            tempPoints.clear();
        }
    }

    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(WIN_W, WIN_H);
    glutInitWindowPosition(150, 80);
    glutCreateWindow("2D Interactive Graphics GUI - C++ & OpenGL");

    gluOrtho2D(0, WIN_W, 0, WIN_H);

    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutMainLoop();
    return 0;
}