#include <windows.h>
#include <iostream>
#include <GL/glut.h>
#include <math.h>
using namespace std;

GLfloat x, y, radius, twicePi;
int triangleAmount;
int frameNumber = 1;

GLfloat position_c1 = 1.6f, speed_c1 = 0.01f;
GLfloat position_c2 = 2.4f, speed_c2 = 0.01f;
GLfloat position_c3 = -0.9f, speed_c3 = 0.01f;
GLfloat position_c4 = 0.9f, speed_c4 = 0.01f;
GLfloat position_rain = 0.0f, speed_rain = 0.05f;
GLfloat position_rain2 = 2.0f, speed_rain2 = 0.05f;
int cnt = 0, flag = 0, r = 0;

#define PI 3.14159265358979323846

// Windmill position modifiers
GLfloat windmillX = 0.0f;
GLfloat windmillY = 0.0f;

void windmill(){
    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
    glTranslatef(windmillX + 0.8f, windmillY -1.23f, 0.0f);

    glColor3ub(0, 0, 255);
    glBegin(GL_POLYGON);
        glVertex2i(-80, 27);
        glVertex2i(-80, 25);
        glVertex2i(-65, 25);
        glVertex2i(-65, 27);
    glEnd();

    glColor3ub(255, 255, 255);
    glBegin(GL_POLYGON);
        glVertex2i(-77, 50);
        glVertex2i(-79, 27);
        glVertex2i(-66, 27);
        glVertex2i(-67, 50);
    glEnd();

    glColor3ub(0, 102, 204);
    glBegin(GL_TRIANGLES);
        glVertex2i(-79, 50);
        glVertex2i(-72, 63);
        glVertex2i(-66, 50);
    glEnd();

    glTranslatef(-73, 56.6f, 0.0f);
    glRotated(frameNumber * (-180.0/500), 0, 0, 1);

    // Wing 1
    glColor3ub(204, 229, 255);
    glBegin(GL_POLYGON);
        glVertex2i(0, 1);
        glVertex2i(0, 0);
        glVertex2i(20, 0);
        glVertex2i(20, 1);
    glEnd();

    glColor3ub(255, 51, 51);
    glBegin(GL_POLYGON);
        glVertex2i(3, 5);
        glVertex2i(3, 1);
        glVertex2i(20, 1);
        glVertex2i(20, 5);
    glEnd();

    // Wing 2
    glColor3ub(204, 229, 255);
    glBegin(GL_POLYGON);
        glVertex2i(0, 1);
        glVertex2i(0, 0);
        glVertex2i(-20, 0);
        glVertex2i(-20, 1);
    glEnd();

    glColor3ub(255, 51, 51);
    glBegin(GL_POLYGON);
        glVertex2i(-3, -4);
        glVertex2i(-3, 0);
        glVertex2i(-20, 0);
        glVertex2i(-20, -4);
    glEnd();

    glRotatef(90, 0, 0, 1);

    // Wing 3
    glColor3ub(204, 229, 255);
    glBegin(GL_POLYGON);
        glVertex2i(0, 1);
        glVertex2i(0, 0);
        glVertex2i(20, 0);
        glVertex2i(20, 1);
    glEnd();

    glColor3ub(255, 51, 51);
    glBegin(GL_POLYGON);
        glVertex2i(3, 5);
        glVertex2i(3, 1);
        glVertex2i(20, 1);
        glVertex2i(20, 5);
    glEnd();

    // Wing 4
    glColor3ub(204, 229, 255);
    glBegin(GL_POLYGON);
        glVertex2i(0, 1);
        glVertex2i(0, 0);
        glVertex2i(-20, 0);
        glVertex2i(-20, 1);
    glEnd();

    glColor3ub(255, 51, 51);
    glBegin(GL_POLYGON);
        glVertex2i(-3, -4);
        glVertex2i(-3, 0);
        glVertex2i(-20, 0);
        glVertex2i(-20, -4);
    glEnd();

    // Center Circle
    x = 0.0f, y = 0.0f, radius = 2.0f;
    triangleAmount = 50;
    twicePi = 2.0f * PI;

    glColor3ub(255, 51, 51);
    glBegin(GL_TRIANGLE_FAN);
        glVertex2i((int)x, (int)y);
        for (int i = 0; i <= triangleAmount; i++) {
            glVertex2i((int)(x + (radius * cos(i * twicePi / triangleAmount))),
                       (int)(y + (radius * sin(i * twicePi / triangleAmount))));
        }
    glEnd();

    glLoadIdentity();
}

void handle_keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case 'w': windmillY += 0.1f; break; // up
        case 's': windmillY -= 0.1f; break; // down
        case 'a': windmillX -= 0.1f; break; // left
        case 'd': windmillX += 0.1f; break; // right
    }
    glutPostRedisplay();
}

void inigl() {
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    gluOrtho2D(-200, 200, -100, 100);
}

// Dummy placeholders for missing functions
void day() {
    glClear(GL_COLOR_BUFFER_BIT);
    windmill();
    glFlush();
}
void update_windmill(int) {
    frameNumber++;
    glutPostRedisplay();
    glutTimerFunc(30, update_windmill, 0);
}
void update_car1(int) { glutTimerFunc(20, update_car1, 0); }
void update_rain(int) { glutTimerFunc(100, update_rain, 0); }

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(1430, 800);
    glutInitWindowPosition(0, 0);
    glutCreateWindow("Windmill Movement Demo");
    glutDisplayFunc(day);
    inigl();
    glutTimerFunc(30, update_windmill, 0);
    glutTimerFunc(20, update_car1, 0);
    glutTimerFunc(100, update_rain, 0);
    glutKeyboardFunc(handle_keyboard);
    glutMainLoop();
    return 0;
}
