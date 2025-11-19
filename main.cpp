#include <GL/gl.h>
#include<stdio.h>
#include<math.h>
#include <GL/glut.h>
#include <cstdlib>
#define MAX_RAIN 500

bool isRaining = false;
float rainY[MAX_RAIN];
float rainX[MAX_RAIN];
float rainSpeed[MAX_RAIN];
float shift1 = 0;
float shift2 = 0;
float shift3 = 0;
float rainOffset = 0;
bool rainOn = false;
float snowOffset = 0;
bool snowOn = true;
bool nightMode = false;

float trainShift = 200;
float bx = -200;

float bird_offset = 0;      // To move birds on X-axis
bool bird_flying = false;   // Flag to control movement

void init(void)
{
    glClearColor(0.0, 0.9, 0.9, 0.0);
    glMatrixMode(GL_PROJECTION);
    gluOrtho2D(0, 200, 0, 160);
}

void rain()
{
    if (isRaining)
    {
        // Draw the raindrops
        glColor3f(1.0, 1.0, 1.0);  // white color for snow
        for (int i = 0; i < MAX_RAIN; i++)
        {
            glLineWidth(3.0);
            glBegin(GL_LINES);
            glVertex2f(rainX[i], rainY[i]);
            glVertex2f(rainX[i], rainY[i] - 5);
            glEnd();


            rainY[i] -= rainSpeed[i];

            if (rainY[i] < 0)
            {
                rainY[i] = 160;
                rainX[i] = rand() % 200;
                rainSpeed[i] = (rand() % 3 + 1) * 0.5f;  // Random speed
            }
        }
    }
}

void circle(GLfloat rx, GLfloat ry, GLfloat cx, GLfloat cy)
{
    glBegin(GL_POLYGON);
    glVertex2f(cx, cy);
    for (int i = 0; i <= 360; i++)
    {
        float angle = i * 3.1416 / 180;
        float x = rx * cos(angle);
        float y = ry * sin(angle);
        glVertex2f((x + cx), (y + cy));
    }
    glEnd();
}

void train()
{
    // Train road
    glBegin(GL_QUADS);
    glColor3f(0.663, 0.663, 0.663);
    glVertex2d(0, 0);
    glVertex2d(0, 12);
    glVertex2d(200, 12);
    glVertex2d(200, 0);
    glEnd();

    // Train animation
    float totalLength = 30 + 5 + 3 * 30 + 2.5 * 5;
    trainShift -= .5; // Train speed
    if (trainShift + totalLength < 0)
        trainShift = 200;
}

void drawTrain()
{
    //locomotive
    glColor3f(1.0, 0.0, 0.0); // Red
    glBegin(GL_QUADS);
    glVertex2d(trainShift, 2.5);
    glVertex2d(trainShift, 10);
    glVertex2d(trainShift + 30, 10);
    glVertex2d(trainShift + 30, 2.5);
    glEnd();

    // Draw locomotive wheels as black circles
    glColor3f(0.0, 0.0, 0.0);
    circle(2, 2, trainShift + 8, 2.5);    // Left wheel
    circle(2, 2, trainShift + 22, 2.5);   // Right wheel

    // Define bogie parameters
    int numBogies = 3;
    float bogieLength = 30;
    float bogieGap = 5;

    //Connector between locomotive and first bogie
    glColor3f(0.0, 0.0, 0.0);
    // Black color for connector
    glBegin(GL_QUADS);
    glVertex2d(trainShift + 30, 4);   // End of bogie
    glVertex2d(trainShift + 30, 8);
    glVertex2d(trainShift + 30 + bogieGap, 8); // Start of first bogie
    glVertex2d(trainShift + 30 + bogieGap, 4);
    glEnd();

    // Draw all bogies
    for (int i = 0; i < numBogies; i++)
    {
        float bogieX = trainShift + 30 + bogieGap + i * (bogieLength + bogieGap);
        // Draw the bogie body
        glColor3f(0.0, 0.0, 1.0); // Blue color for bogie
        glBegin(GL_QUADS);
        glVertex2d(bogieX, 2.5);
        glVertex2d(bogieX, 10);
        glVertex2d(bogieX + bogieLength, 10);
        glVertex2d(bogieX + bogieLength, 2.5);
        glEnd();

        // Bogie wheels
        glColor3f(0.0, 0.0, 0.0);
        circle(2, 2, bogieX + 8, 2.5);
        circle(2, 2, bogieX + 22, 2.5);

        //  connector
        if (i < numBogies - 1)
        {
            glColor3f(0.0, 0.0, 0.0);
            glBegin(GL_QUADS);
            glVertex2d(bogieX + bogieLength, 4);
            glVertex2d(bogieX + bogieLength, 8);
            glVertex2d(bogieX + bogieLength + bogieGap, 8);
            glVertex2d(bogieX + bogieLength + bogieGap, 4);
            glEnd();
        }
    }
}

void threeTree()
{
// round tree 01
    //shikor
    glBegin(GL_QUADS);
    glColor3f(0.6, 0.275, 0);
    glVertex2d(114-102, 100);
    glVertex2d(114-102, 115);
    glVertex2d(119-102, 115);
    glVertex2d(119-102, 100);
    glEnd();

    //leaf
    glColor3f(0.212, 0.612, 0.145);
    circle(4, 5, 27-16, 41+76);
    circle(3,4, 28.5-16, 44.5+76);
    circle(3,4, 31-16, 46.5+76);
    circle(3,4, 33.5-16, 44.5+76);
    circle(4,5, 36-16, 41+76);
    circle(3,4, 33-16, 41+76);

    //triangle tree 01
    //trunk shikor
    glBegin(GL_QUADS);
    glColor3f(0.6, 0.275, 0);
    glVertex2d(30, 100);
    glVertex2d(30, 115);
    glVertex2d(34, 115);
    glVertex2d(34, 100);
    glEnd();

    //leaf
    //tree 1
    glBegin(GL_TRIANGLES);
    glColor3f(0.212, 0.612, 0.145);
    glVertex2d(85.5+31-84.5, 109);
    glVertex2d(79.5+31-84.5, 103);
    glVertex2d(91.5+31-84.5, 103);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3f(0.212, 0.612, 0.145);
    glVertex2d(85.5+31-84.5, 112);
    glVertex2d(79.5+31-84.5, 106);
    glVertex2d(91.5+31-84.5, 106);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3f(0.212, 0.612, 0.145);
    glVertex2d(85.5+31-84.5, 115);
    glVertex2d(79.5+31-84.5, 109);
    glVertex2d(91.5+31-84.5, 109);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3f(0.212, 0.612, 0.145);
    glVertex2d(85.5+31-84.5, 118);
    glVertex2d(79.5+31-84.5, 112);
    glVertex2d(91.5+31-84.5, 112);
    glEnd();

    //tree 2
//triangle tree 02
//trunk shikor

    float tx = 53;
    glBegin(GL_QUADS);
    glColor3f(0.6, 0.275, 0);
    glVertex2d(30 + tx, 100);
    glVertex2d(30 + tx, 115);
    glVertex2d(34 + tx, 115);
    glVertex2d(34 + tx, 100);
    glEnd();

//leaf

    glBegin(GL_TRIANGLES);
    glColor3f(0.212, 0.612, 0.145);
    glVertex2d(85.5 + 31 - 84.5 + tx, 109);
    glVertex2d(79.5 + 31 - 84.5 + tx, 103);
    glVertex2d(91.5 + 31 - 84.5 + tx, 103);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3f(0.212, 0.612, 0.145);
    glVertex2d(85.5 + 31 - 84.5 + tx, 112);
    glVertex2d(79.5 + 31 - 84.5 + tx, 106);
    glVertex2d(91.5 + 31 - 84.5 + tx, 106);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3f(0.212, 0.612, 0.145);
    glVertex2d(85.5 + 31 - 84.5 + tx, 115);
    glVertex2d(79.5 + 31 - 84.5 + tx, 109);
    glVertex2d(91.5 + 31 - 84.5 + tx, 109);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3f(0.212, 0.612, 0.145);
    glVertex2d(85.5 + 31 - 84.5 + tx, 118);
    glVertex2d(79.5 + 31 - 84.5 + tx, 112);
    glVertex2d(91.5 + 31 - 84.5 + tx, 112);
    glEnd();
}

void tree()
{


    for (int i = 0; i < 6; i++)
    {
        float tx1 = 53;
        float ty1 = -36 - (i * 10);

        // === SHADOW ===
        float shadowOffset = 1.0;

        // Trunk shadow
        glBegin(GL_QUADS);
        glColor3f(0.0, 0.0, 0.0);
        glVertex2d(30 + tx1 + shadowOffset, 100 + ty1 + shadowOffset);
        glVertex2d(30 + tx1 + shadowOffset, 115 + ty1 + shadowOffset);
        glVertex2d(34 + tx1 + shadowOffset, 115 + ty1 + shadowOffset);
        glVertex2d(34 + tx1 + shadowOffset, 100 + ty1 + shadowOffset);
        glEnd();

        // Leaf shadow
        glBegin(GL_TRIANGLES);
        glColor3f(0.0, 0.0, 0.0);
        glVertex2d(85.5 + 31 - 84.5 + tx1 + shadowOffset, 109 + ty1 + shadowOffset);
        glVertex2d(79.5 + 31 - 84.5 + tx1 + shadowOffset, 103 + ty1 + shadowOffset);
        glVertex2d(91.5 + 31 - 84.5 + tx1 + shadowOffset, 103 + ty1 + shadowOffset);
        glEnd();

        glBegin(GL_TRIANGLES);
        glVertex2d(85.5 + 31 - 84.5 + tx1 + shadowOffset, 112 + ty1 + shadowOffset);
        glVertex2d(79.5 + 31 - 84.5 + tx1 + shadowOffset, 106 + ty1 + shadowOffset);
        glVertex2d(91.5 + 31 - 84.5 + tx1 + shadowOffset, 106 + ty1 + shadowOffset);
        glEnd();

        glBegin(GL_TRIANGLES);
        glVertex2d(85.5 + 31 - 84.5 + tx1 + shadowOffset, 115 + ty1 + shadowOffset);
        glVertex2d(79.5 + 31 - 84.5 + tx1 + shadowOffset, 109 + ty1 + shadowOffset);
        glVertex2d(91.5 + 31 - 84.5 + tx1 + shadowOffset, 109 + ty1 + shadowOffset);
        glEnd();

        glBegin(GL_TRIANGLES);
        glVertex2d(85.5 + 31 - 84.5 + tx1 + shadowOffset, 118 + ty1 + shadowOffset);
        glVertex2d(79.5 + 31 - 84.5 + tx1 + shadowOffset, 112 + ty1 + shadowOffset);
        glVertex2d(91.5 + 31 - 84.5 + tx1 + shadowOffset, 112 + ty1 + shadowOffset);
        glEnd();

        // === ORIGINAL TREE ===

        // Trunk
        glBegin(GL_QUADS);
        glColor3f(0.6, 0.275, 0);
        glVertex2d(30 + tx1, 100 + ty1);
        glVertex2d(30 + tx1, 115 + ty1);
        glVertex2d(34 + tx1, 115 + ty1);
        glVertex2d(34 + tx1, 100 + ty1);
        glEnd();

        // Leaves
        glBegin(GL_TRIANGLES);
        glColor3f(0.212, 0.612, 0.145);
        glVertex2d(85.5 + 31 - 84.5 + tx1, 109 + ty1);
        glVertex2d(79.5 + 31 - 84.5 + tx1, 103 + ty1);
        glVertex2d(91.5 + 31 - 84.5 + tx1, 103 + ty1);
        glEnd();

        glBegin(GL_TRIANGLES);
        glVertex2d(85.5 + 31 - 84.5 + tx1, 112 + ty1);
        glVertex2d(79.5 + 31 - 84.5 + tx1, 106 + ty1);
        glVertex2d(91.5 + 31 - 84.5 + tx1, 106 + ty1);
        glEnd();

        glBegin(GL_TRIANGLES);
        glVertex2d(85.5 + 31 - 84.5 + tx1, 115 + ty1);
        glVertex2d(79.5 + 31 - 84.5 + tx1, 109 + ty1);
        glVertex2d(91.5 + 31 - 84.5 + tx1, 109 + ty1);
        glEnd();

        glBegin(GL_TRIANGLES);
        glVertex2d(85.5 + 31 - 84.5 + tx1, 118 + ty1);
        glVertex2d(79.5 + 31 - 84.5 + tx1, 112 + ty1);
        glVertex2d(91.5 + 31 - 84.5 + tx1, 112 + ty1);
        glEnd();
    }

    for (int i = 0; i < 6; i++)
    {
        float tx1 = 53;
        float ty1 = -36 - (i * 10);

        // === SHADOW ===
        float shadowOffset = 1.0;

        // Trunk shadow
        glBegin(GL_QUADS);
        glColor3f(0.0, 0.0, 0.0);
        glVertex2d(30 + tx1 + shadowOffset, 100 + ty1 + shadowOffset);
        glVertex2d(30 + tx1 + shadowOffset, 115 + ty1 + shadowOffset);
        glVertex2d(34 + tx1 + shadowOffset, 115 + ty1 + shadowOffset);
        glVertex2d(34 + tx1 + shadowOffset, 100 + ty1 + shadowOffset);
        glEnd();

        // Leaf shadow
        glBegin(GL_TRIANGLES);
        glColor3f(0.0, 0.0, 0.0);
        glVertex2d(85.5 + 31 - 84.5 + tx1 + shadowOffset, 109 + ty1 + shadowOffset);
        glVertex2d(79.5 + 31 - 84.5 + tx1 + shadowOffset, 103 + ty1 + shadowOffset);
        glVertex2d(91.5 + 31 - 84.5 + tx1 + shadowOffset, 103 + ty1 + shadowOffset);
        glEnd();

        glBegin(GL_TRIANGLES);
        glVertex2d(85.5 + 31 - 84.5 + tx1 + shadowOffset, 112 + ty1 + shadowOffset);
        glVertex2d(79.5 + 31 - 84.5 + tx1 + shadowOffset, 106 + ty1 + shadowOffset);
        glVertex2d(91.5 + 31 - 84.5 + tx1 + shadowOffset, 106 + ty1 + shadowOffset);
        glEnd();

        glBegin(GL_TRIANGLES);
        glVertex2d(85.5 + 31 - 84.5 + tx1 + shadowOffset, 115 + ty1 + shadowOffset);
        glVertex2d(79.5 + 31 - 84.5 + tx1 + shadowOffset, 109 + ty1 + shadowOffset);
        glVertex2d(91.5 + 31 - 84.5 + tx1 + shadowOffset, 109 + ty1 + shadowOffset);
        glEnd();

        glBegin(GL_TRIANGLES);
        glVertex2d(85.5 + 31 - 84.5 + tx1 + shadowOffset, 118 + ty1 + shadowOffset);
        glVertex2d(79.5 + 31 - 84.5 + tx1 + shadowOffset, 112 + ty1 + shadowOffset);
        glVertex2d(91.5 + 31 - 84.5 + tx1 + shadowOffset, 112 + ty1 + shadowOffset);
        glEnd();

        // === ORIGINAL TREE black ===

        // Trunk
        glBegin(GL_QUADS);
        glColor3f(0.6, 0.275, 0);
        glVertex2d(30 + tx1, 100 + ty1);
        glVertex2d(30 + tx1, 115 + ty1);
        glVertex2d(34 + tx1, 115 + ty1);
        glVertex2d(34 + tx1, 100 + ty1);
        glEnd();

        // Leaves
        glBegin(GL_TRIANGLES);
        glColor3f(0.212, 0.612, 0.145);
        glVertex2d(85.5 + 31 - 84.5 + tx1, 109 + ty1);
        glVertex2d(79.5 + 31 - 84.5 + tx1, 103 + ty1);
        glVertex2d(91.5 + 31 - 84.5 + tx1, 103 + ty1);
        glEnd();

        glBegin(GL_TRIANGLES);
        glVertex2d(85.5 + 31 - 84.5 + tx1, 112 + ty1);
        glVertex2d(79.5 + 31 - 84.5 + tx1, 106 + ty1);
        glVertex2d(91.5 + 31 - 84.5 + tx1, 106 + ty1);
        glEnd();

        glBegin(GL_TRIANGLES);
        glVertex2d(85.5 + 31 - 84.5 + tx1, 115 + ty1);
        glVertex2d(79.5 + 31 - 84.5 + tx1, 109 + ty1);
        glVertex2d(91.5 + 31 - 84.5 + tx1, 109 + ty1);
        glEnd();

        glBegin(GL_TRIANGLES);
        glVertex2d(85.5 + 31 - 84.5 + tx1, 118 + ty1);
        glVertex2d(79.5 + 31 - 84.5 + tx1, 112 + ty1);
        glVertex2d(91.5 + 31 - 84.5 + tx1, 112 + ty1);
        glEnd();
    }

//tree 3
//triangle tree 03
//trunk shikor

    for (int i = 0; i < 6; i++)
    {
        float tx1 = 53;
        float ty1 = -36 - (i * 10); // move each tree down

        // Trunk
        glBegin(GL_QUADS);
        glColor3f(0.6, 0.275, 0);
        glVertex2d(30 + tx1, 100 + ty1);
        glVertex2d(30 + tx1, 115 + ty1);
        glVertex2d(34 + tx1, 115 + ty1);
        glVertex2d(34 + tx1, 100 + ty1);
        glEnd();

        // Leaves
        glBegin(GL_TRIANGLES);
        glColor3f(0.212, 0.612, 0.145);
        glVertex2d(85.5 + 31 - 84.5 + tx1, 109 + ty1);
        glVertex2d(79.5 + 31 - 84.5 + tx1, 103 + ty1);
        glVertex2d(91.5 + 31 - 84.5 + tx1, 103 + ty1);
        glEnd();

        glBegin(GL_TRIANGLES);
        glColor3f(0.212, 0.612, 0.145);
        glVertex2d(85.5 + 31 - 84.5 + tx1, 112 + ty1);
        glVertex2d(79.5 + 31 - 84.5 + tx1, 106 + ty1);
        glVertex2d(91.5 + 31 - 84.5 + tx1, 106 + ty1);
        glEnd();

        glBegin(GL_TRIANGLES);
        glColor3f(0.212, 0.612, 0.145);
        glVertex2d(85.5 + 31 - 84.5 + tx1, 115 + ty1);
        glVertex2d(79.5 + 31 - 84.5 + tx1, 109 + ty1);
        glVertex2d(91.5 + 31 - 84.5 + tx1, 109 + ty1);
        glEnd();

        glBegin(GL_TRIANGLES);
        glColor3f(0.212, 0.612, 0.145);
        glVertex2d(85.5 + 31 - 84.5 + tx1, 118 + ty1);
        glVertex2d(79.5 + 31 - 84.5 + tx1, 112 + ty1);
        glVertex2d(91.5 + 31 - 84.5 + tx1, 112 + ty1);
        glEnd();
    }

    for (int i = 0; i < 6; i++)
    {
        float tx1 = -26;
        float ty1 = -36 - (i * 10); // each tree drops down
        float shadowOffset = 1.0;

        //SHADOW

        // Trunk shadow
        glBegin(GL_QUADS);
        glColor3f(0.0, 0.0, 0.0);
        glVertex2d(30 + tx1 + shadowOffset, 100 + ty1 + shadowOffset);
        glVertex2d(30 + tx1 + shadowOffset, 115 + ty1 + shadowOffset);
        glVertex2d(34 + tx1 + shadowOffset, 115 + ty1 + shadowOffset);
        glVertex2d(34 + tx1 + shadowOffset, 100 + ty1 + shadowOffset);
        glEnd();

        // Leaf shadows
        glBegin(GL_TRIANGLES);
        glColor3f(0.0, 0.0, 0.0);
        glVertex2d(85.5 + 31 - 84.5 + tx1 + shadowOffset, 109 + ty1 + shadowOffset);
        glVertex2d(79.5 + 31 - 84.5 + tx1 + shadowOffset, 103 + ty1 + shadowOffset);
        glVertex2d(91.5 + 31 - 84.5 + tx1 + shadowOffset, 103 + ty1 + shadowOffset);
        glEnd();

        glBegin(GL_TRIANGLES);
        glVertex2d(85.5 + 31 - 84.5 + tx1 + shadowOffset, 112 + ty1 + shadowOffset);
        glVertex2d(79.5 + 31 - 84.5 + tx1 + shadowOffset, 106 + ty1 + shadowOffset);
        glVertex2d(91.5 + 31 - 84.5 + tx1 + shadowOffset, 106 + ty1 + shadowOffset);
        glEnd();

        glBegin(GL_TRIANGLES);
        glVertex2d(85.5 + 31 - 84.5 + tx1 + shadowOffset, 115 + ty1 + shadowOffset);
        glVertex2d(79.5 + 31 - 84.5 + tx1 + shadowOffset, 109 + ty1 + shadowOffset);
        glVertex2d(91.5 + 31 - 84.5 + tx1 + shadowOffset, 109 + ty1 + shadowOffset);
        glEnd();

        glBegin(GL_TRIANGLES);
        glVertex2d(85.5 + 31 - 84.5 + tx1 + shadowOffset, 118 + ty1 + shadowOffset);
        glVertex2d(79.5 + 31 - 84.5 + tx1 + shadowOffset, 112 + ty1 + shadowOffset);
        glVertex2d(91.5 + 31 - 84.5 + tx1 + shadowOffset, 112 + ty1 + shadowOffset);
        glEnd();

        // === ORIGINAL TREE ===

        // Trunk
        glBegin(GL_QUADS);
        glColor3f(0.6, 0.275, 0);
        glVertex2d(30 + tx1, 100 + ty1);
        glVertex2d(30 + tx1, 115 + ty1);
        glVertex2d(34 + tx1, 115 + ty1);
        glVertex2d(34 + tx1, 100 + ty1);
        glEnd();

        // Leaves
        glBegin(GL_TRIANGLES);
        glColor3f(0.212, 0.612, 0.145);
        glVertex2d(85.5 + 31 - 84.5 + tx1, 109 + ty1);
        glVertex2d(79.5 + 31 - 84.5 + tx1, 103 + ty1);
        glVertex2d(91.5 + 31 - 84.5 + tx1, 103 + ty1);
        glEnd();

        glBegin(GL_TRIANGLES);
        glVertex2d(85.5 + 31 - 84.5 + tx1, 112 + ty1);
        glVertex2d(79.5 + 31 - 84.5 + tx1, 106 + ty1);
        glVertex2d(91.5 + 31 - 84.5 + tx1, 106 + ty1);
        glEnd();

        glBegin(GL_TRIANGLES);
        glVertex2d(85.5 + 31 - 84.5 + tx1, 115 + ty1);
        glVertex2d(79.5 + 31 - 84.5 + tx1, 109 + ty1);
        glVertex2d(91.5 + 31 - 84.5 + tx1, 109 + ty1);
        glEnd();

        glBegin(GL_TRIANGLES);
        glVertex2d(85.5 + 31 - 84.5 + tx1, 118 + ty1);
        glVertex2d(79.5 + 31 - 84.5 + tx1, 112 + ty1);
        glVertex2d(91.5 + 31 - 84.5 + tx1, 112 + ty1);
        glEnd();
    }

    for (int i = 0; i < 6; i++)
    {
        float tx1 = -26;
        float ty1 = -36 - (i * 10); // move each tree 40 units down

        // Trunk
        glBegin(GL_QUADS);
        glColor3f(0.6, 0.275, 0);
        glVertex2d(30 + tx1, 100 + ty1);
        glVertex2d(30 + tx1, 115 + ty1);
        glVertex2d(34 + tx1, 115 + ty1);
        glVertex2d(34 + tx1, 100 + ty1);
        glEnd();

        // Leaves
        glBegin(GL_TRIANGLES);
        glColor3f(0.212, 0.612, 0.145);
        glVertex2d(85.5 + 31 - 84.5 + tx1, 109 + ty1);
        glVertex2d(79.5 + 31 - 84.5 + tx1, 103 + ty1);
        glVertex2d(91.5 + 31 - 84.5 + tx1, 103 + ty1);
        glEnd();

        glBegin(GL_TRIANGLES);
        glColor3f(0.212, 0.612, 0.145);
        glVertex2d(85.5 + 31 - 84.5 + tx1, 112 + ty1);
        glVertex2d(79.5 + 31 - 84.5 + tx1, 106 + ty1);
        glVertex2d(91.5 + 31 - 84.5 + tx1, 106 + ty1);
        glEnd();

        glBegin(GL_TRIANGLES);
        glColor3f(0.212, 0.612, 0.145);
        glVertex2d(85.5 + 31 - 84.5 + tx1, 115 + ty1);
        glVertex2d(79.5 + 31 - 84.5 + tx1, 109 + ty1);
        glVertex2d(91.5 + 31 - 84.5 + tx1, 109 + ty1);
        glEnd();

        glBegin(GL_TRIANGLES);
        glColor3f(0.212, 0.612, 0.145);
        glVertex2d(85.5 + 31 - 84.5 + tx1, 118 + ty1);
        glVertex2d(79.5 + 31 - 84.5 + tx1, 112 + ty1);
        glVertex2d(91.5 + 31 - 84.5 + tx1, 112 + ty1);
        glEnd();
    }


// Street Light 1st x-axis
    for (int i = 0; i < 6; i++)
    {
        float offsetX = i * 18.0f - 45.0f;

        // Pole (shorter)
        glBegin(GL_QUADS);
        glColor3f(0.3, 0.3, 0.3); // dark gray
        glVertex2d(31.5 + offsetX, 100 - 20);
        glVertex2d(31.5 + offsetX, 115 - 20);
        glVertex2d(32.5 + offsetX, 115 - 20);
        glVertex2d(32.5 + offsetX, 100 - 20);
        glEnd();

        // Lamp Head (lowered)
        glBegin(GL_QUADS);
        glColor3f(0.2, 0.2, 0.2); // darker gray
        glVertex2d(28 + offsetX, 115 - 35);
        glVertex2d(28 + offsetX, 117 - 35);
        glVertex2d(36 + offsetX, 117 - 35);
        glVertex2d(36 + offsetX, 115 - 35);
        glEnd();

        // Light Bulb or Glow (lowered with head)
        glBegin(GL_POLYGON);
        if (nightMode)
            glColor3f(1, 1, 0.129);
        else
            glColor3f(1, 1, 0.855); // light yellow glow
        for (int j = 0; j < 360; j += 20)
        {
            float rad = j * 3.14159 / 180;
            float x = 32 + offsetX + 2 * cos(rad);
            float y = 114 - 20 + 2 * sin(rad);
            glVertex2d(x, y);
        }
        glEnd();
    }

// 3rd Quarter Street Lamps (Looped)
    for (int i = 0; i < 6; i++)
    {
        float offsetX = 92 + i * 18.0f;
        // Pole (shorter)
        glBegin(GL_QUADS);
        glColor3f(0.3, 0.3, 0.3); // dark gray
        glVertex2d(31.5 + offsetX, 100 - 20);
        glVertex2d(31.5 + offsetX, 115 - 20);
        glVertex2d(32.5 + offsetX, 115 - 20);
        glVertex2d(32.5 + offsetX, 100 - 20);
        glEnd();

        // Lamp Head (lowered)
        glBegin(GL_QUADS);
        glColor3f(0.2, 0.2, 0.2); // darker gray
        glVertex2d(28 + offsetX, 115 - 35);
        glVertex2d(28 + offsetX, 117 - 35);
        glVertex2d(36 + offsetX, 117 - 35);
        glVertex2d(36 + offsetX, 115 - 35);
        glEnd();

        // Light Bulb or Glow (lowered with head)
        glBegin(GL_POLYGON);

        if (nightMode)
            glColor3f(1, 1, 0.129);
        else
            glColor3f(1, 1, 0.855); // light yellow glow
        for (int j = 0; j < 360; j += 20)
        {
            float rad = j * 3.14159 / 180;
            float x = 32 + offsetX + 2 * cos(rad);
            float y = 114 - 20 + 2 * sin(rad);
            glVertex2d(x, y);
        }
        glEnd();
    }
}

void sky()
{
//sky

    if (nightMode)
        glColor3f(0.298, 0.341, 0.306);
    else
        glColor3f(0.412, 0.8, 1.0);
    //glColor3f(0.412, 0.8, 1.0);
    glBegin(GL_QUADS);
    glVertex2d(0, 0);
    glVertex2d(0, 160);
    glVertex2d(200, 160);
    glVertex2d(200, 0);
    glEnd();


}

void bird()
{
    glColor3f(0, 0, 0); // Black color

    glBegin(GL_LINE_STRIP);
    glVertex2d(20 + bird_offset, 145 + bird_offset);
    glVertex2d(23 + bird_offset, 148 + bird_offset);
    glVertex2d(26 + bird_offset, 145 + bird_offset);
    glEnd();

    glBegin(GL_LINE_STRIP);
    glVertex2d(50 + bird_offset, 148 + bird_offset);
    glVertex2d(53 + bird_offset, 151 + bird_offset);
    glVertex2d(56 + bird_offset, 148 + bird_offset);
    glEnd();

    glBegin(GL_LINE_STRIP);
    glVertex2d(80 + bird_offset, 143 + bird_offset);
    glVertex2d(83 + bird_offset, 146 + bird_offset);
    glVertex2d(86 + bird_offset, 143 + bird_offset);
    glEnd();

    glBegin(GL_LINE_STRIP);
    glVertex2d(110 + bird_offset, 147 + bird_offset);
    glVertex2d(113 + bird_offset, 150 + bird_offset);
    glVertex2d(116 + bird_offset, 147 + bird_offset);
    glEnd();

    glBegin(GL_LINE_STRIP);
    glVertex2d(140 + bird_offset, 144 + bird_offset);
    glVertex2d(143 + bird_offset, 147 + bird_offset);
    glVertex2d(146 + bird_offset, 144 + bird_offset);
    glEnd();

    glBegin(GL_LINE_STRIP);
    glVertex2d(170 + bird_offset, 149 + bird_offset);
    glVertex2d(173 + bird_offset, 152 + bird_offset);
    glVertex2d(176 + bird_offset, 149 + bird_offset);
    glEnd();

    glBegin(GL_LINE_STRIP);
    glVertex2d(190 + bird_offset, 142 + bird_offset);
    glVertex2d(193 + bird_offset, 145 + bird_offset);
    glVertex2d(196 + bird_offset, 142 + bird_offset);
    glEnd();
}


void updateBird(int value)
{
    if (bird_flying)
    {
        bird_offset -= 1.2;

        if (bird_offset < -100)
            bird_offset = 20;

        glutPostRedisplay();
    }

    glutTimerFunc(16, updateBird, 0);
}

void rail_line()
{
//rail line
    glBegin(GL_QUADS);
    glColor3f(0.051, 0.051, 0.051);
    glVertex2d(0, 0);
    glVertex2d(0, 3);
    glVertex2d(200, 3);
    glVertex2d(200, 0);
    glEnd();

    //white mark in rail line
    for (float x = 2; x < 200; x += 5)
    {
        glBegin(GL_QUADS);
        glColor3f(1, 1, 1);
        glVertex2d(x, 0);
        glVertex2d(x, 3);
        glVertex2d(x+1, 3);
        glVertex2d(x+1, 0);
        glEnd();
    }
}

void river()
{
// River boarder  mati
    glBegin(GL_POLYGON);
    glColor3f(0.82, 0.694, 0.125);
    glVertex2d(154, 14);
    glVertex2d(163, 27);
    glVertex2d(166, 37);
    glVertex2d(168, 47);
    glVertex2d(170, 57);
    glVertex2d(173, 67);
    glVertex2d(178, 74);
    glVertex2d(183, 78);
    glVertex2d(188, 80);
    glVertex2d(193, 81);
    glVertex2d(198, 82);
    glVertex2d(198, 16);
    glEnd();

    // River water
    glBegin(GL_POLYGON);
    glColor3f(0.353, 0.675, 1); // Light blue river color
    glVertex2d(155, 14);
    glVertex2d(165, 25);
    glVertex2d(168, 35);
    glVertex2d(170, 45);
    glVertex2d(172, 55);
    glVertex2d(175, 65);
    glVertex2d(180, 72);
    glVertex2d(185, 76);
    glVertex2d(190, 78);
    glVertex2d(195, 79);
    glVertex2d(200, 80);
    glVertex2d(200, 14); // Close right edge of the river
    glEnd();

// Water wave effects
    glColor3f(1, 1, 1);

    glBegin(GL_LINES);
// Lower part
    glVertex2d(160, 20);
    glVertex2d(170, 22);
    glVertex2d(165, 28);
    glVertex2d(175, 30);

// Middle part
    glVertex2d(168, 40);
    glVertex2d(180, 42);
    glVertex2d(172, 48);
    glVertex2d(185, 50);

// Upper part
    glVertex2d(175, 58);
    glVertex2d(188, 60);
    glVertex2d(180, 68);
    glVertex2d(195, 70);

    glEnd();
}

bool boatMoving = false;
float boatX = 176.5f, boatY = 26.0f;

void boat()
{
    // Boat lathi (stick)
    glBegin(GL_QUADS);
    glColor3f(0, 0, 0);
    glVertex2d(boatX + 0.5, boatY + 0);
    glVertex2d(boatX + 1.5, boatY + 8);
    glVertex2d(boatX + 2.0, boatY + 8);
    glVertex2d(boatX + 1.0, boatY + 0);
    glEnd();

    circle(1.5, .5, boatX + 1, boatY);

    // Boat body
    glBegin(GL_QUADS);
    glColor3f(0.439, 0.439, 0.439);
    glVertex2d(boatX - 6, boatY + 2);
    glVertex2d(boatX - 8, boatY + 6);
    glVertex2d(boatX + 6, boatY + 6);
    glVertex2d(boatX + 4, boatY + 2);
    glEnd();
}

bool shipMoving = false;
float shipX = 176.0f, shipY = 41.0f;

void ship()
{
    // Ship Body
    glBegin(GL_QUADS);
    glColor3f(1, 0, 0);  // Red color
    glVertex2d(shipX + 4, shipY + 0);
    glVertex2d(shipX, shipY + 4);
    glVertex2d(shipX + 20, shipY + 4);
    glVertex2d(shipX + 16, shipY + 0);
    glEnd();

    // Ship upper deck
    glBegin(GL_QUADS);
    glColor3f(0.729, 0.729, 0.729);
    glVertex2d(shipX + 4, shipY + 4);
    glVertex2d(shipX + 4, shipY + 6);
    glVertex2d(shipX + 16, shipY + 6);
    glVertex2d(shipX + 16, shipY + 4);
    glEnd();

    // Ship top deck
    glBegin(GL_QUADS);
    glColor3f(1, 0.145, 0.616);
    glVertex2d(shipX + 6, shipY + 6);
    glVertex2d(shipX + 6, shipY + 8);
    glVertex2d(shipX + 14, shipY + 8);
    glVertex2d(shipX + 14, shipY + 6);
    glEnd();

    // Ship windows (circle)
    glColor3f(1, 1, 1);
    circle(0.8, 1.6, shipX + 6, shipY + 3);
    circle(0.8, 1.6, shipX + 9, shipY + 3);
    circle(0.8, 1.6, shipX + 12, shipY + 3);
}

void road()
{
//  road y axis
    glBegin(GL_QUADS);

    if (nightMode)
        glColor3f(0.243, 0.259, 0.247);
    else
        glColor3f(0.42, 0.42, 0.404);

    glVertex2d(90, 12);
    glVertex2d(90, 80);
    glVertex2d(110, 80);
    glVertex2d(110, 12);
    glEnd();


    for (int i = 0; i < 6; i++)
    {
        float yOffset = i * 12;

        glBegin(GL_QUADS);
        glColor3f(1, 1, 1);
        glVertex2d(100, 14 + yOffset);
        glVertex2d(100, 20 + yOffset);
        glVertex2d(101, 20 + yOffset);
        glVertex2d(101, 14 + yOffset);
        glEnd();
    }



    //  road x axis
    glBegin(GL_QUADS);
    if (nightMode)
        glColor3f(0.22, 0.22, 0.22);
    else
        glColor3f(0.42, 0.42, 0.404);

    glVertex2d(0, 80);
    glVertex2d(0, 100);
    glVertex2d(200, 100);
    glVertex2d(200, 80);
    glEnd();

    //white boarder of x axis road
    glBegin(GL_QUADS);
    glColor3f(1, 1, 1);
    glVertex2d(0, 80);
    glVertex2d(0, 81);
    glVertex2d(200, 81);
    glVertex2d(200, 80);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(1, 1, 1);
    glVertex2d(0, 100);
    glVertex2d(0, 99);
    glVertex2d(200, 99);
    glVertex2d(200, 100);
    glEnd();

// divided line between x axis road
    for (float x = 2; x < 200; x += 12)
    {
        glBegin(GL_QUADS);
        glColor3f(1, 1, 1);
        glVertex2d(x, 90);
        glVertex2d(x, 91);
        glVertex2d(x + 4, 91);
        glVertex2d(x + 4, 90);
        glEnd();
    }
}

void box1()
{
// 1st box
    //background

    if (nightMode)
        glColor3f(0.843, 0.859, 0.847);
    else
        glColor3f(0.165, 1, 0.345);
    glBegin(GL_QUADS);
    //glColor3f(0.961, 0.663, 0.357);
    glVertex2d(0,12);
    glVertex2d(0, 80);
    glVertex2d(90, 80);
    glVertex2d(90, 12);
    glEnd();
//white slim bar
    glBegin(GL_QUADS);
    glColor3f(1, 1, 1);
    glVertex2d(0,12);
    glVertex2d(0, 14);
    glVertex2d(90, 14);
    glVertex2d(90, 12);
    glEnd();
//lamp traingle
    glBegin(GL_TRIANGLES);
    glColor3f(0,0,0);
    glVertex2d(90, 80);
    glVertex2d(84, 80);
    glVertex2d(90,74);
    glEnd();

//traffic light

// Pole (shorter)
// Pole (shorter) without offset
    glBegin(GL_QUADS);
    glColor3f(0.3, 0.3, 0.3); // dark gray
    glVertex2d(87, 80); // 100 - 20
    glVertex2d(87, 88); // 115 - 20
    glVertex2d(88, 88); // 115 - 20
    glVertex2d(88, 80); // 100 - 20
    glEnd();

// Pole (shorter) without offset
    glBegin(GL_QUADS);
    glColor3f(0.3, 0.3, 0.3); // dark gray
    glVertex2d(87+25, 80); // 100 - 20
    glVertex2d(87+25, 88); // 115 - 20
    glVertex2d(88+25, 88); // 115 - 20
    glVertex2d(88+25, 80); // 100 - 20
    glEnd();

}

void box2()
{
// 2nd box


    glBegin(GL_QUADS);
    //glColor3f(0, 1, 0.1);
    glVertex2d(0, 100);
    glVertex2d(0, 110);
    glVertex2d(200, 110);
    glVertex2d(200, 100);
    glEnd();

    //sky
    if (nightMode)
        glColor3f(0.243, 0.259, 0.247);
    else
        glColor3f(0.412, 0.8, 1.0);

    glBegin(GL_QUADS);
    glVertex2d(90, 110);
    glVertex2d(90, 160);
    glVertex2d(110, 160);
    glVertex2d(110, 110);
    glEnd();
}

void box3()
{
    // 3rd box
//backround
    if (nightMode)
        glColor3f(0.843, 0.859, 0.847);
    else
        glColor3f(0.165, 1, 0.345);
    glBegin(GL_QUADS);
    //glColor3f(0.961, 0.663, 0.357);
    glVertex2d(110, 12);
    glVertex2d(110, 80);
    glVertex2d(200, 80);
    glVertex2d(200, 12);
    glEnd();
//border
    glBegin(GL_QUADS);
    glColor3f(1, 1, 1);
    glVertex2d(110, 12);
    glVertex2d(110, 14);
    glVertex2d(200, 14);
    glVertex2d(200, 12);
    glEnd();
//traingle road lamp
    glBegin(GL_TRIANGLES);
    glColor3f(0,0,0);
    glVertex2d(110, 80);
    glVertex2d(116, 80);
    glVertex2d(110, 74);
    glEnd();


    river();
    boat();
    ship();

}

void hospital()
{


//hospital
    glColor3f(0.961, 0.514, 0.063);
    circle(30, 18, 50, 53);
    glColor3f(0.961, 0.663, 0.357);
    circle(30, 18, 50, 50);


//hospital round shape
    glColor3f(0.314, 0.204, 0.639);
    circle(3, 1, 43, 66.5);
    circle(3, 1, 44, 66.5);
    circle(3, 1, 45, 67);
    circle(3, 1, 46, 67);
    circle(3, 1, 47, 67);
    circle(3, 1, 48, 67.5);
    circle(3, 1, 49, 67.5);
    circle(3, 1, 50, 67.5);
    circle(3, 1, 51, 67);
    circle(3, 1, 52, 67);
    circle(3, 1, 53, 67.2);
    circle(3, 1, 54.5, 67);
    circle(3, 1, 55, 66.5);
    circle(3, 1, 56, 66.5);
    circle(3, 1, 57, 66.5);

    glBegin(GL_QUADS);
    glColor3f(0.961, 0.663, 0.357);
    glVertex2d(60, 40);
    glVertex2d(60, 80);
    glVertex2d(80, 80);
    glVertex2d(80, 40);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.961, 0.663, 0.357);
    glVertex2d(60-40, 40);
    glVertex2d(60-40, 80);
    glVertex2d(80-40, 80);
    glVertex2d(80-40, 40);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(1, 1, 1);
    glVertex2d(46, 66);
    glVertex2d(46, 78);
    glVertex2d(54, 78);
    glVertex2d(54, 66);
    glEnd();

//red
    glBegin(GL_QUADS);
    glColor3f(1, 0.098, 0);
    glVertex2d(49.5, 68);
    glVertex2d(49.5, 76);
    glVertex2d(51, 76);
    glVertex2d(51, 68);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(1, 0.098, 0);
    glVertex2d(47, 72);
    glVertex2d(47, 74);
    glVertex2d(53, 74);
    glVertex2d(53, 72);
    glEnd();

//hospital body
    glBegin(GL_QUADS);
    glColor3f(0.314, 0.204, 0.639);
    glVertex2d(35, 40);
    glVertex2d(35, 66.5);
    glVertex2d(64, 66.5);
    glVertex2d(64, 40);
    glEnd();

//hospital window

    float wwx = -10;
    glBegin(GL_QUADS);
    glColor3f(1, 1, 1);
    glVertex2d(42, 62+wwx);
    glVertex2d(42, 66+wwx);
    glVertex2d(46, 66+wwx);
    glVertex2d(46, 62+wwx);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(1, 1, 1);
    glVertex2d(42+6, 62+wwx);
    glVertex2d(42+6, 66+wwx);
    glVertex2d(46+6, 66+wwx);
    glVertex2d(46+6, 62+wwx);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(1, 1, 1);
    glVertex2d(42+12, 62+wwx);
    glVertex2d(42+12, 66+wwx);
    glVertex2d(46+12, 66+wwx);
    glVertex2d(46+12, 62+wwx);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(1, 1, 1);
    glVertex2d(42, 62-6+wwx);
    glVertex2d(42, 66-6+wwx);
    glVertex2d(46, 66-6+wwx);
    glVertex2d(46, 62-6+wwx);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(1, 1, 1);
    glVertex2d(42+6, 62-6+wwx);
    glVertex2d(42+6, 66-6+wwx);
    glVertex2d(46+6, 66-6+wwx);
    glVertex2d(46+6, 62-6+wwx);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(1, 1, 1);
    glVertex2d(42+12, 62-6+wwx);
    glVertex2d(42+12, 66-6+wwx);
    glVertex2d(46+12, 66-6+wwx);
    glVertex2d(46+12, 62-6+wwx);
    glEnd();

//hospital door
    glBegin(GL_QUADS);
    glColor3f(0.961, 0.514, 0.063);
    glVertex2d(48, 40);
    glVertex2d(48, 50);
    glVertex2d(52, 50);
    glVertex2d(52, 40);
    glEnd();
}

void sun()
{

    if (nightMode)
    {
        //moon
        glColor3f(1.0, 1.0, 1.0);
        circle(4.5, 5.5, 190, 150);
        glColor3f(0.298, 0.341, 0.306);
        circle(4.5, 5.5, 188.5, 151);

    }
    else
    {
        //sun
        glColor3f(1, 0.949, 0.588);
        circle(7, 9, 79, 148.5);

        glColor3f(1, 0.984, 0);
        circle(6, 8, 79, 148.5);

        glColor3f(1, 0.992, 0.529);
        circle(5, 7, 79, 148.5);
    }
}

void sunflower()
{
    float sx1 = 50, sy1 = -20;

    glColor3f(1, 1, 1);
    circle(7, 9, 79 + sx1, 148.5 + sy1);

    glColor3f(0.957, 1, 0.047);
    circle(6, 8, 79 + sx1, 148.5 + sy1);

    glColor3f(0.827, 0.859, 0.114);
    circle(5, 7, 79 + sx1, 148.5 + sy1);
}



float cloudOffsetX = 0.0f;


void clouds()
{
    glColor3f(1, 1, 1);

    // Cloud 1
    circle(6, 7, 20 + cloudOffsetX, 145);
    circle(6, 7, 26 + cloudOffsetX, 150);
    circle(6, 7, 26 + cloudOffsetX, 145);
    circle(6, 7, 30 + cloudOffsetX, 150);
    circle(6, 7, 32 + cloudOffsetX, 145);

    // Cloud 2
    int cx = 30;
    circle(6, 7, 20 + cx + cloudOffsetX, 145);
    circle(6, 7, 26 + cx + cloudOffsetX, 150);
    circle(6, 7, 26 + cx + cloudOffsetX, 145);
    circle(6, 7, 30 + cx + cloudOffsetX, 150);
    circle(6, 7, 32 + cx + cloudOffsetX, 145);

    // Cloud 3
    int dx = 44, dy = 8;
    circle(6, 7, 20 + dx + cloudOffsetX, 145 - dy);
    circle(6, 7, 26 + dx + cloudOffsetX, 150 - dy);
    circle(6, 7, 26 + dx + cloudOffsetX, 145 - dy);
    circle(6, 7, 30 + dx + cloudOffsetX, 150 - dy);
    circle(6, 7, 32 + dx + cloudOffsetX, 145 - dy);
}
void update_clouds(int v)
{
    cloudOffsetX += 0.2f;

    if (cloudOffsetX > 100.0f)
        cloudOffsetX = -50.0f;

    glutPostRedisplay();
    glutTimerFunc(30, update_clouds, 0);
}

void window1()
{
    // Draw  windows using a loop
    int rows = 5;
    int cols = 7;
    int windowWidth = 4;
    int windowHeight = 4;
    float gapX = 2.5;
    int gapY = 4;

    for (int row = 0; row < rows; row++)
    {
        for (int col = 0; col < cols; col++)
        {
            double offsetX = col * (windowWidth + gapX);
            double offsetY = row * -(windowHeight + gapY); // move down
            glBegin(GL_QUADS);
            glColor3f(0.565, 0.718, 1);
            glVertex2d(28 + offsetX, 100 - offsetY);
            glVertex2d(28 + offsetX, 104 - offsetY);
            glVertex2d(32 + offsetX, 104 - offsetY);
            glVertex2d(32 + offsetX, 100 - offsetY);
            glEnd();
        }
    }

}

void window2()
{
    int rows = 5;
    int cols = 9;
    int windowWidth = 4;
    int windowHeight = 4;
    float gapX = 2.5;
    int gapY = 4;


    for (int row = 0; row < rows; row++)
    {
        for (int col = 0; col < cols; col++)
        {
            double offsetX = col * (windowWidth + gapX);
            double offsetY = row * -(windowHeight + gapY); // move down

            glBegin(GL_QUADS);
            glColor3f(0.565, 0.718, 1);
            glVertex2d(115 + offsetX, 100 - offsetY);
            glVertex2d(115 + offsetX, 104 - offsetY);
            glVertex2d(119 + offsetX, 104 - offsetY);
            glVertex2d(119 + offsetX, 100 - offsetY);
            glEnd();
        }
    }
}

void bgBuilding()
{
    glBegin(GL_QUADS);
    glColor3f(0.761, 0.91, 1);
    glVertex2d(0, 100);
    glVertex2d(0, 136);
    glVertex2d(4, 136);
    glVertex2d(4, 100);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.761, 0.91, 1);
    glVertex2d(4, 100);
    glVertex2d(4, 130);
    glVertex2d(6, 130);
    glVertex2d(6, 100);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.729, 0.839, 0.941);
    glVertex2d(6, 100);
    glVertex2d(6, 136);
    glVertex2d(10, 136);
    glVertex2d(10, 100);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.729, 0.839, 0.941);
    glVertex2d(10, 100);
    glVertex2d(10, 140);
    glVertex2d(16, 140);
    glVertex2d(16, 100);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.729, 0.839, 0.941);
    glVertex2d(24, 100);
    glVertex2d(24, 142);
    glVertex2d(40, 142);
    glVertex2d(40, 100);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.729, 0.839, 0.941);
    glVertex2d(40,100);
    glVertex2d(40, 146);
    glVertex2d(44, 146);
    glVertex2d(44, 100);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.729, 0.839, 0.941);
    glVertex2d(44, 100);
    glVertex2d(44, 150);
    glVertex2d(48, 150);
    glVertex2d(48, 100);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.729, 0.839, 0.941);
    glVertex2d(48, 100);
    glVertex2d(48, 154);
    glVertex2d(56, 154);
    glVertex2d(56, 100);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.729, 0.839, 0.941);
    glVertex2d(56, 100);
    glVertex2d(56, 158);
    glVertex2d(58, 158);
    glVertex2d(58, 100);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.729, 0.839, 0.941);
    glVertex2d(58, 100);
    glVertex2d(58, 152);
    glVertex2d(66, 152);
    glVertex2d(66, 100);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.729, 0.839, 0.941);
    glVertex2d(66, 100);
    glVertex2d(66, 140);
    glVertex2d(76, 140);
    glVertex2d(76, 100);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.729, 0.839, 0.941);
    glVertex2d(76, 100);
    glVertex2d(76, 120);
    glVertex2d(90, 120);
    glVertex2d(90, 100);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.729, 0.839, 0.941);
    glVertex2d(110, 100);
    glVertex2d(110, 140);
    glVertex2d(120, 140);
    glVertex2d(120, 100);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.729, 0.839, 0.941);
    glVertex2d(120, 100);
    glVertex2d(120, 148);
    glVertex2d(134, 148);
    glVertex2d(134, 100);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.729, 0.839, 0.941);
    glVertex2d(134, 100);
    glVertex2d(134, 156);
    glVertex2d(152, 156);
    glVertex2d(152, 100);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.729, 0.839, 0.941);
    glVertex2d(152, 100);
    glVertex2d(152, 150);
    glVertex2d(160, 150);
    glVertex2d(160, 100);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.729, 0.839, 0.941);
    glVertex2d(160, 100);
    glVertex2d(160, 154);
    glVertex2d(168, 154);
    glVertex2d(168, 100);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.729, 0.839, 0.941);
    glVertex2d(168, 100);
    glVertex2d(168, 144);
    glVertex2d(176, 144);
    glVertex2d(176, 100);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.729, 0.839, 0.941);
    glVertex2d(180, 100);
    glVertex2d(180, 120);
    glVertex2d(186, 120);
    glVertex2d(186, 100);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.729, 0.839, 0.941);
    glVertex2d(186, 100);
    glVertex2d(186, 130);
    glVertex2d(194, 130);
    glVertex2d(194, 100);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.729, 0.839, 0.941);
    glVertex2d(194, 100);
    glVertex2d(194, 140);
    glVertex2d(202, 140);
    glVertex2d(202, 100);
    glEnd();

    window1();
    window2();
}

void building()
{

    // round tree 02
    //shikor
    glBegin(GL_QUADS);
    glColor3f(0.6, 0.275, 0);
    glVertex2d(115, 100);
    glVertex2d(115, 120);
    glVertex2d(120, 120);
    glVertex2d(120, 100);
    glEnd();

    //leaf
    glColor3f(0.212, 0.612, 0.145);
    circle(10, 10, 114, 125); //bashardho,lomba,x,y
    circle(11, 7, 118, 133);
    circle(13, 10, 123, 133);
    circle(10, 10, 123, 125);

    //building 1
    glBegin(GL_QUADS);
    glColor3f(0.91, 0.761, 0.392); //body color
    glVertex2d(90, 100);
    glVertex2d(90, 120);
    glVertex2d(110, 120);
    glVertex2d(110, 100);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3f(0.604, 0.039, 0.62);
    glVertex2d(100, 130);
    glVertex2d(88, 118);
    glVertex2d(112, 118);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3f(0.91, 0.761, 0.392);
    glVertex2d(100, 126);
    glVertex2d(93, 118);
    glVertex2d(107, 118);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(1, 1, 1);
    glVertex2d(98, 118);
    glVertex2d(98, 122);
    glVertex2d(102, 122);
    glVertex2d(102, 118);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0, 0.345, 1);
    glVertex2d(99, 119);
    glVertex2d(99, 121);
    glVertex2d(101, 121);
    glVertex2d(101, 119);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.004, 0.345, 0.988);
    glVertex2d(92, 110);
    glVertex2d(92, 116);
    glVertex2d(98, 116);
    glVertex2d(98, 110);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.004, 0.345, 0.988);
    glVertex2d(92+10, 110);
    glVertex2d(92+10, 116);
    glVertex2d(98+10, 116);
    glVertex2d(98+10, 110);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.004, 0.345, 0.988);
    glVertex2d(92, 110-8);
    glVertex2d(92, 116-8);
    glVertex2d(98, 116-8);
    glVertex2d(98, 110-8);
    glEnd();


    glBegin(GL_QUADS);
    glColor3f(0.004, 0.345, 0.988);
    glVertex2d(92+10, 110-8);
    glVertex2d(92+10, 116-8);
    glVertex2d(98+10, 116-8);
    glVertex2d(98+10, 110-8);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(1, 1, 1);
    glVertex2d(94.5, 110);
    glVertex2d(94.5, 116);
    glVertex2d(95.5, 116);
    glVertex2d(95.5, 110);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(1, 1, 1);
    glVertex2d(94.5+10, 110);
    glVertex2d(94.5+10, 116);
    glVertex2d(95.5+10, 116);
    glVertex2d(95.5+10, 110);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(1, 1, 1);
    glVertex2d(94.5, 110-8);
    glVertex2d(94.5, 116-8);
    glVertex2d(95.5, 116-8);
    glVertex2d(95.5, 110-8);
    glEnd();


    glBegin(GL_QUADS);
    glColor3f(1, 1, 1);
    glVertex2d(94.5+10, 110-8);
    glVertex2d(94.5+10, 116-8);
    glVertex2d(95.5+10, 116-8);
    glVertex2d(95.5+10, 110-8);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(1, 1, 1);
    glVertex2d(92,112.5);
    glVertex2d(92, 113.5);
    glVertex2d(98, 113.5);
    glVertex2d(98, 112.5);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(1, 1, 1);
    glVertex2d(92+10,112.5);
    glVertex2d(92+10, 113.5);
    glVertex2d(98+10, 113.5);
    glVertex2d(98+10, 112.5);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(1, 1, 1);
    glVertex2d(92,112.5-8);
    glVertex2d(92, 113.5-8);
    glVertex2d(98, 113.5-8);
    glVertex2d(98, 112.5-8);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(1, 1, 1);
    glVertex2d(92+10,112.5-8);
    glVertex2d(92+10, 113.5-8);
    glVertex2d(98+10, 113.5-8);
    glVertex2d(98+10, 112.5-8);
    glEnd();


    glBegin(GL_QUADS);
    glColor3f(0.451, 0.294, 0);
    glVertex2d(92, 116);
    glVertex2d(91.5, 117);
    glVertex2d(98.5, 117);
    glVertex2d(98, 116);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.451, 0.294, 0);
    glVertex2d(92+10, 116);
    glVertex2d(91.5+10, 117);
    glVertex2d(98.5+10, 117);
    glVertex2d(98+10, 116);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.451, 0.294, 0);
    glVertex2d(92, 116-8);
    glVertex2d(91.5, 117-8);
    glVertex2d(98.5, 117-8);
    glVertex2d(98, 116-8);
    glEnd();
    glBegin(GL_QUADS);
    glColor3f(0.451, 0.294, 0);
    glVertex2d(92+10, 116-8);
    glVertex2d(91.5+10, 117-8);
    glVertex2d(98.5+10, 117-8);
    glVertex2d(98+10, 116-8);
    glEnd();

    // building 2

    glBegin(GL_QUADS);
    glColor3f(0.086, 0.192, 0.42);
    glVertex2d(124, 100);
    glVertex2d(124, 130);
    glVertex2d(136, 130);
    glVertex2d(136, 100);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.141, 0.216, 0.38);
    glVertex2d(124, 130);
    glVertex2d(123, 131);
    glVertex2d(137, 131);
    glVertex2d(136, 130);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.922, 0.922, 0.922);
    glVertex2d(132, 124);
    glVertex2d(132, 126);
    glVertex2d(134, 126);
    glVertex2d(134, 124);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.922, 0.922, 0.922);
    glVertex2d(132, 124-10);
    glVertex2d(132, 126-10);
    glVertex2d(134, 126-10);
    glVertex2d(134, 124-10);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.922, 0.922, 0.922);
    glVertex2d(132, 124-20);
    glVertex2d(132, 126-20);
    glVertex2d(134, 126-20);
    glVertex2d(134, 124-20);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0, 0.318, 1);
    glVertex2d(125, 120);
    glVertex2d(125, 128);
    glVertex2d(131, 128);
    glVertex2d(131, 120);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(1, 1, 1);
    glVertex2d(126, 121);
    glVertex2d(126, 127);
    glVertex2d(130, 127);
    glVertex2d(130, 121);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.4, 0.4, 0.4);
    glVertex2d(125, 120);
    glVertex2d(125, 123);
    glVertex2d(131, 123);
    glVertex2d(131, 120);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0, 0.318, 1);
    glVertex2d(125, 120-10);
    glVertex2d(125, 128-10);
    glVertex2d(131, 128-10);
    glVertex2d(131, 120-10);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0, 0.318, 1);
    glVertex2d(125, 120-20);
    glVertex2d(125, 128-20);
    glVertex2d(131, 128-20);
    glVertex2d(131, 120-20);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(1, 1, 1);
    glVertex2d(126, 121-10);
    glVertex2d(126, 127-10);
    glVertex2d(130, 127-10);
    glVertex2d(130, 121-10);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(1, 1, 1);
    glVertex2d(126, 121-20);
    glVertex2d(126, 127-20);
    glVertex2d(130, 127-20);
    glVertex2d(130, 121-20);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.4, 0.4, 0.4);
    glVertex2d(125, 120-10);
    glVertex2d(125, 123-10);
    glVertex2d(131, 123-10);
    glVertex2d(131, 120-10);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.4, 0.4, 0.4);
    glVertex2d(125, 120-20);
    glVertex2d(125, 123-20);
    glVertex2d(131, 123-20);
    glVertex2d(131, 120-20);
    glEnd();

    int bl = 10;

    glBegin(GL_QUADS);
    glColor3f(0.086, 0.192, 0.42);
    glVertex2d(124 + bl, 100);
    glVertex2d(124 + bl, 130);
    glVertex2d(136 + bl, 130);
    glVertex2d(136 + bl, 100);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.141, 0.216, 0.38);
    glVertex2d(124 + bl, 130);
    glVertex2d(123 + bl, 131);
    glVertex2d(137 + bl, 131);
    glVertex2d(136 + bl, 130);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.922, 0.922, 0.922);
    // Original: (132,124), (132,126), (134,126), (134,124)
    glVertex2d(132 + bl, 124);
    glVertex2d(132 + bl, 126);
    glVertex2d(134 + bl, 126);
    glVertex2d(134 + bl, 124);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.922, 0.922, 0.922);
    glVertex2d(132 + bl, 114);
    glVertex2d(132 + bl, 116);
    glVertex2d(134 + bl, 116);
    glVertex2d(134 + bl, 114);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.922, 0.922, 0.922);
    glVertex2d(132 + bl, 104);
    glVertex2d(132 + bl, 106);
    glVertex2d(134 + bl, 106);
    glVertex2d(134 + bl, 104);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0, 0.318, 1);
    // Original: (125,120), (125,128), (131,128), (131,120)
    glVertex2d(125 + bl, 120);
    glVertex2d(125 + bl, 128);
    glVertex2d(131 + bl, 128);
    glVertex2d(131 + bl, 120);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(1, 1, 1);
    // Original: (126,121), (126,127), (130,127), (130,121)
    glVertex2d(126 + bl, 121);
    glVertex2d(126 + bl, 127);
    glVertex2d(130 + bl, 127);
    glVertex2d(130 + bl, 121);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.4, 0.4, 0.4);

    glVertex2d(125 + bl, 120);
    glVertex2d(125 + bl, 123);
    glVertex2d(131 + bl, 123);
    glVertex2d(131 + bl, 120);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0, 0.318, 1);
    glVertex2d(125 + bl, 110);
    glVertex2d(125 + bl, 118);
    glVertex2d(131 + bl, 118);
    glVertex2d(131 + bl, 110);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0, 0.318, 1);
    glVertex2d(125 + bl, 100);
    glVertex2d(125 + bl, 108);
    glVertex2d(131 + bl, 108);
    glVertex2d(131 + bl, 100);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(1, 1, 1);
    glVertex2d(126 + bl, 111);
    glVertex2d(126 + bl, 117);
    glVertex2d(130 + bl, 117);
    glVertex2d(130 + bl, 111);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(1, 1, 1);
    glVertex2d(126 + bl, 101);
    glVertex2d(126 + bl, 107);
    glVertex2d(130 + bl, 107);
    glVertex2d(130 + bl, 101);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.4, 0.4, 0.4);
    glVertex2d(125 + bl, 110);
    glVertex2d(125 + bl, 113);
    glVertex2d(131 + bl, 113);
    glVertex2d(131 + bl, 110);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.4, 0.4, 0.4);
    glVertex2d(125 + bl, 100);
    glVertex2d(125 + bl, 103);
    glVertex2d(131 + bl, 103);
    glVertex2d(131 + bl, 100);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3f(1, 0, 0);
    glVertex2d(135, 141);
    glVertex2d(124, 131);
    glVertex2d(146, 131);
    glEnd();
}

void windmill1()
{
    float xw = 18;
    float cx = 82 + xw;  // Center x
    float cy = 140;      // Center y
    float radius = 1.0;  // Circle radius (hub)
    int num_segments = 40;

    float time = glutGet(GLUT_ELAPSED_TIME) / 1000.0f; // seconds
    float angle = time * 90.0f; // degrees, rotates 90 deg per second

    // Draw the pillar
    glBegin(GL_QUADS);
    if (nightMode)
    {
        glColor3f(1,1,1);
    }
    else
    {
        glColor3f(0.322, 0.318, 0.314); // Lighter color for day mode
    }
    glVertex2d(77 + xw, 100);
    glVertex2d(81 + xw, 140);
    glVertex2d(83 + xw, 140);
    glVertex2d(87 + xw, 100);
    glEnd();

    // Function to draw one blade
    auto drawBlade = [&](float angleDeg, float length, float width)
    {
        float rad = angleDeg * 3.1415926f / 180.0f;
        float dx = cos(rad);
        float dy = sin(rad);
        float px = -dy;
        float py = dx;

        float tipX = cx + dx * length;
        float tipY = cy + dy * length;

        float base1X = cx + px * width;
        float base1Y = cy + py * width;

        float base2X = cx - px * width;
        float base2Y = cy - py * width;

        glBegin(GL_TRIANGLES);
        glVertex2f(tipX, tipY);
        glVertex2f(base1X, base1Y);
        glVertex2f(base2X, base2Y);
        glEnd();
    };

    // Rotate and draw the blades
    glPushMatrix();
    glTranslatef(cx, cy, 0);
    glRotatef(angle, 0, 0, 1);
    glTranslatef(-cx, -cy, 0);

    glColor3f(0.2, 0.6, 1);
    drawBlade(0,   15, 2);   // Blade 1
    glColor3f(0.1, 0.8, 0.4);
    drawBlade(120, 15, 2);   // Blade 2
    glColor3f(1, 0.7, 0.2);
    drawBlade(240, 15, 2);   // Blade 3
    glPopMatrix();

    // Draw center circle (hub)
    glColor3f(0, 0, 0); // Black
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= num_segments; i++)
    {
        float a = 2.0f * 3.1415926f * i / num_segments;
        float dx = cos(a) * radius;
        float dy = sin(a) * radius;
        glVertex2f(cx + dx, cy + dy);
    }
    glEnd();
}

void bighouse()
{
    glBegin(GL_QUADS);
    glColor3f(0.78, 0.663, 0.008);
    glVertex2d(150, 100);
    glVertex2d(150, 120);
    glVertex2d(160,120);
    glVertex2d(160, 100);
    glEnd();
    glBegin(GL_QUADS);
    glColor3f(0.78, 0.663, 0.008);
    glVertex2d(160, 100);
    glVertex2d(160, 120);
    glVertex2d(170,125);
    glVertex2d(170, 100);
    glEnd();
    //glLineWidth(2.0);
    glBegin(GL_LINES);
    glColor3f(0.98, 0.965, 0.82);
    glVertex2d(160, 100);
    glVertex2d(160, 120);
    glEnd();
    glBegin(GL_TRIANGLES);
    glColor3f(1, 0.102, 0.102);
    glVertex2d(150, 120);
    glVertex2d(155, 125);
    glVertex2d(160,120);
    glEnd();
    glBegin(GL_QUADS);
    glColor3f(0, 0.38, 0.969);
    glVertex2d(160, 120);
    glVertex2d(155, 125);
    glVertex2d(170,125);
    glVertex2d(170, 120);
    glEnd();
    int s,k=0;
    for(int i=0; i<2; i++)
    {
        glBegin(GL_QUADS);
        glColor3f(1, 1, 1);
        glVertex2d(152, 105+k);
        glVertex2d(152, 110+k);
        glVertex2d(158,110+k);
        glVertex2d(158,105+k);
        glEnd();
        glBegin(GL_QUADS);
        glColor3f( 0.129, 0.573, 0.929);
        glVertex2d(153, 106+k);
        glVertex2d(153, 109+k);
        glVertex2d(157,109+k);
        glVertex2d(157,106+k);
        glEnd();

        k=k+9;
    }
    k=0;
    for(int i=0; i<2; i++)
    {
        glBegin(GL_QUADS);
        glColor3f(1, 1, 1);
        glVertex2d(162, 105+k);
        glVertex2d(162, 110+k);
        glVertex2d(168,110+k);
        glVertex2d(168,105+k);
        glEnd();
        glBegin(GL_QUADS);
        glColor3f( 0.129, 0.573, 0.929);
        glVertex2d(163, 106+k);
        glVertex2d(163, 109+k);
        glVertex2d(167,109+k);
        glVertex2d(167,106+k);
        glEnd();

        k=k+9;
    }
    glBegin(GL_LINES);
    glColor3f(0.98, 0.965, 0.82);
    glVertex2d(150, 112);
    glVertex2d(160, 112);
    glEnd();
    glBegin(GL_LINES);
    glColor3f(0.98, 0.965, 0.82);
    glVertex2d(150, 104);
    glVertex2d(160, 104);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.231, 0.212, 0.047);
    glVertex2d(162, 100);
    glVertex2d(162, 103);
    glVertex2d(165, 103);
    glVertex2d(165, 100);
    glEnd();
    glBegin(GL_QUADS);
    glColor3f(0.231, 0.212, 0.047);
    glVertex2d(155, 100);
    glVertex2d(155, 103);
    glVertex2d(158, 103);
    glVertex2d(158, 100);
    glEnd();
    glBegin(GL_QUADS);
    glColor3f(0.78, 0.663, 0.008);
    glVertex2d(170, 100);
    glVertex2d(170, 130);
    glVertex2d(190,130);
    glVertex2d(190, 100);
    glEnd();
    glBegin(GL_LINES);
    glColor3f(0.98, 0.965, 0.82);
    glVertex2d(160, 112);
    glVertex2d(190, 112);
    glEnd();
    glBegin(GL_LINES);
    glColor3f(0.98, 0.965, 0.82);
    glVertex2d(160, 104);
    glVertex2d(190, 104);
    glEnd();
    glBegin(GL_LINES);
    glColor3f(0.98, 0.965, 0.82);
    glVertex2d(170, 120);
    glVertex2d(190, 120);
    glEnd();
    glBegin(GL_LINES);
    glColor3f(0.98, 0.965, 0.82);
    glVertex2d(190, 100);
    glVertex2d(190, 130);
    glEnd();
    glBegin(GL_LINES);
    glColor3f(0.98, 0.965, 0.82);
    glVertex2d(170, 100);
    glVertex2d(170, 130);
    glEnd();
    glBegin(GL_TRIANGLES);
    glColor3f(1, 0.212, 0.047);
    glVertex2d(170, 130);
    glVertex2d(170, 140);
    glVertex2d(190,130);
    glEnd();
    k=0;
    for(int i=0; i<3; i++)
    {
        glBegin(GL_QUADS);
        glColor3f(1, 1, 1);
        glVertex2d(172, 105+k);
        glVertex2d(172, 110+k);
        glVertex2d(178,110+k);
        glVertex2d(178,105+k);
        glEnd();
        glBegin(GL_QUADS);
        glColor3f( 0.129, 0.573, 0.929);
        glVertex2d(173, 106+k);
        glVertex2d(173, 109+k);
        glVertex2d(177,109+k);
        glVertex2d(177,106+k);
        glEnd();

        k=k+9;
    }
    k=0;
    for(int i=0; i<3; i++)
    {
        glBegin(GL_QUADS);
        glColor3f(1, 1, 1);
        glVertex2d(182, 105+k);
        glVertex2d(182, 110+k);
        glVertex2d(188,110+k);
        glVertex2d(188,105+k);
        glEnd();
        glBegin(GL_QUADS);
        glColor3f( 0.129, 0.573, 0.929);
        glVertex2d(183, 106+k);
        glVertex2d(183, 109+k);
        glVertex2d(187,109+k);
        glVertex2d(187,106+k);
        glEnd();

        k=k+9;
    }
    glBegin(GL_QUADS);
    glColor3f(0.129, 0.573, 0.929);
    glVertex2d(171, 100);
    glVertex2d(171, 104);
    glVertex2d(189,104);
    glVertex2d(189,100);
    glEnd();
    glLineWidth(10.0f);
    glBegin(GL_LINES);
    glColor3f(1,1,1);
    glVertex2d(180, 100);
    glVertex2d(180, 130);
    glEnd();
    glBegin(GL_LINES);
    glColor3f(1,1,1);
    glVertex2d(190, 100);
    glVertex2d(190, 130);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3f(0.969, 0.055, 0.447);
    glVertex2d(190, 100);
    glVertex2d(193, 118);
    glVertex2d(197,110);
    glEnd();
    glBegin(GL_QUADS);
    glColor3f(0.043, 0, 0.949);
    glVertex2d(190, 100);
    glVertex2d(190, 110);
    glVertex2d(200,110);
    glVertex2d(200,100);
    glEnd();
    glBegin(GL_LINES);
    glColor3f(1,1,1);
    glVertex2d(190, 100);
    glVertex2d(190, 130);
    glEnd();
    glBegin(GL_QUADS);
    glColor3f(1,1,1);
    glVertex2d(192, 102);
    glVertex2d(192,106);
    glVertex2d(198,106);
    glVertex2d(198,102);
    glEnd();
    glBegin(GL_QUADS);
    glColor3f(0, 0, 0);
    glVertex2d(193, 102);
    glVertex2d(193,106);
    glVertex2d(197,106);
    glVertex2d(197,102);
    glEnd();

}

void skytower()
{
    glBegin(GL_QUADS);
    glColor3f(1, 0.51, 0.157);
    glVertex2d(40, 100);
    glVertex2d(40, 140);
    glVertex2d(50,140);
    glVertex2d(50, 100);
    glEnd();
    glBegin(GL_QUADS);
    glColor3f(1, 1, 1);
    glVertex2d(43, 100);
    glVertex2d(43, 104);
    glVertex2d(47,104);
    glVertex2d(47, 100);
    glEnd();
    glBegin(GL_QUADS);
    glColor3f(1, 1, 1);
    glVertex2d(42, 105);
    glVertex2d(42, 110);
    glVertex2d(48,110);
    glVertex2d(48, 105);
    glEnd();
    glBegin(GL_QUADS);
    glColor3f(0.624, 0.82, 0.784);
    glVertex2d(43, 105);
    glVertex2d(43, 110);
    glVertex2d(47,110);
    glVertex2d(47, 105);
    glEnd();
    int w=7;
    for(int i=0; i<4; i++)
    {
        glBegin(GL_QUADS);
        glColor3f(1, 1, 1);
        glVertex2d(42, 105+w);
        glVertex2d(42, 110+w);
        glVertex2d(48,110+w);
        glVertex2d(48, 105+w);
        glEnd();
        glBegin(GL_QUADS);
        glColor3f(0.624, 0.82, 0.784);
        glVertex2d(43, 105+w);
        glVertex2d(43, 110+w);
        glVertex2d(47,110+w);
        glVertex2d(47, 105+w);
        glEnd();
        w=w+7;
    }

}
void skytowerset()
{
    int h=10;
    for(int i=0; i<=2; i++)
    {
        glBegin(GL_QUADS);
        glColor3f(1, 0.51, 0.157);
        glVertex2d(40+h, 100);
        glVertex2d(40+h, 140);
        glVertex2d(50+h,140);
        glVertex2d(50+h, 100);
        glEnd();
        glBegin(GL_QUADS);
        glColor3f(1, 1, 1);
        glVertex2d(43+h, 100);
        glVertex2d(43+h, 104);
        glVertex2d(47+h,104);
        glVertex2d(47+h, 100);
        glEnd();
        glBegin(GL_QUADS);
        glColor3f(1, 1, 1);
        glVertex2d(42+h, 105);
        glVertex2d(42+h, 110);
        glVertex2d(48+h,110);
        glVertex2d(48+h, 105);
        glEnd();
        glBegin(GL_QUADS);
        glColor3f(0.624, 0.82, 0.784);
        glVertex2d(43+h, 105);
        glVertex2d(43+h, 110);
        glVertex2d(47+h,110);
        glVertex2d(47+h, 105);
        glEnd();
        int w=7;
        for(int i=0; i<4; i++)
        {
            glBegin(GL_QUADS);
            glColor3f(1, 1, 1);
            glVertex2d(42+h, 105+w);
            glVertex2d(42+h, 110+w);
            glVertex2d(48+h,110+w);
            glVertex2d(48+h, 105+w);
            glEnd();
            glBegin(GL_QUADS);
            glColor3f(0.624, 0.82, 0.784);
            glVertex2d(43+h, 105+w);
            glVertex2d(43+h, 110+w);
            glVertex2d(47+h,110+w);
            glVertex2d(47+h, 105+w);
            glEnd();
            w=w+7;
        }

        h=h+10;

    }

}

void windmill2()
{
    // Draw the pillar
    float xw = -62;
    float cx = 82 + xw;  // Center x
    float cy = 140;      // Center y
    float radius = 1.0;  // Circle radius (hub)
    int num_segments = 40;

    float time = glutGet(GLUT_ELAPSED_TIME) / 1000.0f; // seconds
    float angle = time * 90.0f; // degrees, rotates 90 deg per second

    // Draw the pillar
    glBegin(GL_QUADS);
    if (nightMode)
    {
        glColor3f(1,1,1);
    }
    else
    {
        glColor3f(0.322, 0.318, 0.314); // Lighter color for day mode
    }
    glVertex2d(77 + xw, 100);
    glVertex2d(81 + xw, 140);
    glVertex2d(83 + xw, 140);
    glVertex2d(87 + xw, 100);
    glEnd();

    // Function to draw one blade
    auto drawBlade = [&](float angleDeg, float length, float width)
    {
        float rad = angleDeg * 3.1415926f / 180.0f;
        float dx = cos(rad);
        float dy = sin(rad);
        float px = -dy;
        float py = dx;

        float tipX = cx + dx * length;
        float tipY = cy + dy * length;

        float base1X = cx + px * width;
        float base1Y = cy + py * width;

        float base2X = cx - px * width;
        float base2Y = cy - py * width;

        glBegin(GL_TRIANGLES);
        glVertex2f(tipX, tipY);
        glVertex2f(base1X, base1Y);
        glVertex2f(base2X, base2Y);
        glEnd();
    };

    // Rotate and draw the blades
    glPushMatrix();
    glTranslatef(cx, cy, 0);
    glRotatef(angle, 0, 0, 1);
    glTranslatef(-cx, -cy, 0);

    glColor3f(0.2, 0.6, 1);
    drawBlade(0,   15, 2);   // Blade 1
    glColor3f(0.1, 0.8, 0.4);
    drawBlade(120, 15, 2);   // Blade 2
    glColor3f(1, 0.7, 0.2);
    drawBlade(240, 15, 2);   // Blade 3
    glPopMatrix();

    // Draw center circle (hub)
    glColor3f(0, 0, 0); // Black
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= num_segments; i++)
    {
        float a = 2.0f * 3.1415926f * i / num_segments;
        float dx = cos(a) * radius;
        float dy = sin(a) * radius;
        glVertex2f(cx + dx, cy + dy);
    }
    glEnd();
}

void  fench()
{
    glLineWidth(5.0f);
    glBegin(GL_LINES);
    glColor3f(0,0,0);
    glVertex2d(2, 13);
    glVertex2d(2,25);
    glEnd();
    glColor3f(1, 0.082, 0);
    circle(2,2,2,25);
    glLineWidth(5.0f);
    glBegin(GL_LINES);
    glColor3f(0,0,0);
    glVertex2d(5, 17);
    glVertex2d(90,17);
    glEnd();
    glLineWidth(5.0f);
    glBegin(GL_LINES);
    glColor3f(0,0,0);
    glVertex2d(5, 21);
    glVertex2d(90,21);
    glEnd();
    int s=0;
    for(int i=0; i<=28; i++)
    {
        glLineWidth(10.0f);
        glBegin(GL_LINES);
        glColor3f(0.361, 0.267, 0.027);
        glVertex2d(5+s, 13);
        glVertex2d(5+s,25);
        glEnd();
        circle(1,2,5+s,25);
        s=s+3;
    }
}

void fench2()
{
    float ffx1 = 110;
    glLineWidth(5.0f);
    glBegin(GL_LINES);
    glColor3f(0, 0, 0);
    glVertex2d(2 + ffx1, 13);
    glVertex2d(2 + ffx1, 25);
    glEnd();

    glColor3f(1, 0.082, 0);
    circle(2, 2, 2 + ffx1, 25);

    glLineWidth(5.0f);
    glBegin(GL_LINES);
    glColor3f(0, 0, 0);
    glVertex2d(5 + ffx1, 17);
    glVertex2d(90 + ffx1, 17);
    glEnd();

    glLineWidth(5.0f);
    glBegin(GL_LINES);
    glColor3f(0, 0, 0);
    glVertex2d(5 + ffx1, 21);
    glVertex2d(90 + ffx1, 21);
    glEnd();

    int s = 0;
    for (int i = 0; i <= 38; i++)
    {
        glLineWidth(10.0f);
        glBegin(GL_LINES);
        glColor3f(0.361, 0.267, 0.027);
        glVertex2d(5 + s + ffx1, 13);
        glVertex2d(5 + s + ffx1, 25);
        glEnd();

        circle(1, 2, 5 + s + ffx1, 25);
        s = s + 3;
    }
}
void tree21()
{
    float x = 17;
    float y = 16;

    // Smaller Tree Trunk
    glColor3f(0.42, 0.255, 0.106); // Brown color
    glBegin(GL_QUADS);
    glVertex2d(x - 2.5, y);         // Bottom Left
    glVertex2d(x + 2.5, y);         // Bottom Right
    glVertex2d(x + 2.5, y + 20);    // Top Right
    glVertex2d(x - 2.5, y + 20);    // Top Left
    glEnd();

    // Smaller Tree Canopy
    glColor3f(0, 0,0); // Dark green
    circle(10, 10, x, y + 30);       // Center top
    circle(9, 9, x - 8, y + 24);     // Left side
    circle(9, 9, x + 8, y + 24);     // Right side
    circle(7, 7, x, y + 20);         // Lower center
}

void tree2 ()
{
    float x = 16;
    float y = 15;

    // Smaller Tree Trunk
    glColor3f(0.42, 0.255, 0.106); // Brown color
    glBegin(GL_QUADS);
    glVertex2d(x - 2.5, y);         // Bottom Left
    glVertex2d(x + 2.5, y);         // Bottom Right
    glVertex2d(x + 2.5, y + 20);    // Top Right
    glVertex2d(x - 2.5, y + 20);    // Top Left
    glEnd();

    // Smaller Tree Canopy
    glColor3f(0, 0.678, 0.055); // Dark green
    circle(10, 10, x, y + 30);       // Center top
    circle(9, 9, x - 8, y + 24);     // Left side
    circle(9, 9, x + 8, y + 24);     // Right side
    circle(7, 7, x, y + 20);         // Lower center
}



void tree3 ()
{
    float x = 8;
    float y = -28;
    // Smaller Tree Canopy
    glColor3f(0.18, 0.369, 0.192); // Dark green
    circle(10, 10, x, y + 30);       // Center top
    circle(9, 9, x - 8, y + 24);     // Left side
    circle(9, 9, x + 8, y + 24);     // Right side
    circle(7, 7, x, y + 20);         // Lower center
}

void tree4 ()
{
    float x = 30;
    float y = -28;
    // Smaller Tree Canopy
    glColor3f(0.18, 0.369, 0.192); // Dark green
    circle(10, 10, x, y + 30);
    circle(9, 9, x - 8, y + 24);
    circle(9, 9, x + 8, y + 24);
    circle(7, 7, x, y + 20);
}

void tree5 ()
{
    float x = 40;
    float y = -30;
    // Smaller Tree Canopy
    glColor3f(0.18, 0.369, 0.192);
    circle(10, 10, x, y + 30);
    circle(9, 9, x - 8, y + 24);
    circle(9, 9, x + 8, y + 24);
    circle(7, 7, x, y + 20);
}

void tree6 ()
{
    float x = 50;
    float y = -32;

    glColor3f(0.18, 0.369, 0.192);
    circle(10, 10, x, y + 30);
    circle(9, 9, x - 8, y + 24);
    circle(9, 9, x + 8, y + 24);
    circle(7, 7, x, y + 20);
}

void tree7 ()
{
    float x = 55;
    float y = -29;

    glColor3f(0.18, 0.369, 0.192);
    circle(10, 10, x, y + 30);
    circle(9, 9, x - 8, y + 24);
    circle(9, 9, x + 8, y + 24);
    circle(7, 7, x, y + 20);
}

void tree8 ()
{
    float x = 65;
    float y = -27;
    // Smaller Tree Canopy
    glColor3f(0.18, 0.369, 0.192); // Dark green
    circle(10, 10, x, y + 30);       // Center top
    circle(9, 9, x - 8, y + 24);     // Left side
    circle(9, 9, x + 8, y + 24);     // Right side
    circle(7, 7, x, y + 20);         // Lower center
}

void tree9 ()
{
    float x = 70;
    float y = -28;
    // Smaller Tree Canopy
    glColor3f(0.18, 0.369, 0.192); // Dark green
    circle(10, 10, x, y + 30);       // Center top
    circle(9, 9, x - 8, y + 24);     // Left side
    circle(9, 9, x + 8, y + 24);     // Right side
    circle(7, 7, x, y + 20);         // Lower center
}

void tree10 ()
{
    float x = 80;
    float y = -30;
    // Smaller Tree Canopy
    glColor3f(0.18, 0.369, 0.192); // Dark green
    circle(10, 10, x, y + 30);       // Center top
    circle(9, 9, x - 8, y + 24);     // Left side
    circle(9, 9, x + 8, y + 24);     // Right side
    circle(7, 7, x, y + 20);         // Lower center
}

void tree11 ()
{
    float x = 90;
    float y = -32;
    // Smaller Tree Canopy
    glColor3f(0.18, 0.369, 0.192); // Dark green
    circle(10, 10, x, y + 30);       // Center top
    circle(9, 9, x - 8, y + 24);     // Left side
    circle(9, 9, x + 8, y + 24);     // Right side
    circle(7, 7, x, y + 20);         // Lower center
}

void tree12 ()
{
    float x = 100;
    float y = -29;
    // Smaller Tree Canopy
    glColor3f(0.18, 0.369, 0.192); // Dark green
    circle(10, 10, x, y + 30);       // Center top
    circle(9, 9, x - 8, y + 24);     // Left side
    circle(9, 9, x + 8, y + 24);     // Right side
    circle(7, 7, x, y + 20);         // Lower center
}

void tree13 ()
{
    float x = 120;
    float y = -32;
    // Smaller Tree Canopy
    glColor3f(0.18, 0.369, 0.192); // Dark green
    circle(10, 10, x, y + 30);       // Center top
    circle(9, 9, x - 8, y + 24);     // Left side
    circle(9, 9, x + 8, y + 24);     // Right side
    circle(7, 7, x, y + 20);         // Lower center
}

void tree14 ()
{
    float x = 130;
    float y = -29;
    // Smaller Tree Canopy
    glColor3f(0.18, 0.369, 0.192); // Dark green
    circle(10, 10, x, y + 30);       // Center top
    circle(9, 9, x - 8, y + 24);     // Left side
    circle(9, 9, x + 8, y + 24);     // Right side
    circle(7, 7, x, y + 20);         // Lower center
}

void tree15 ()
{
    float x = 150;
    float y = -27;
    // Smaller Tree Canopy
    glColor3f(0.18, 0.369, 0.192); // Dark green
    circle(10, 10, x, y + 30);       // Center top
    circle(9, 9, x - 8, y + 24);     // Left side
    circle(9, 9, x + 8, y + 24);     // Right side
    circle(7, 7, x, y + 20);         // Lower center
}

void tree16 ()
{
    float x = 170;
    float y = -28;
    // Smaller Tree Canopy
    glColor3f(0.18, 0.369, 0.192); // Dark green
    circle(10, 10, x, y + 30);       // Center top
    circle(9, 9, x - 8, y + 24);     // Left side
    circle(9, 9, x + 8, y + 24);     // Right side
    circle(7, 7, x, y + 20);         // Lower center
}

void tree17 ()
{
    float x = 190;
    float y = -30;
    // Smaller Tree Canopy
    glColor3f(0.18, 0.369, 0.192); // Dark green
    circle(10, 10, x, y + 30);       // Center top
    circle(9, 9, x - 8, y + 24);     // Left side
    circle(9, 9, x + 8, y + 24);     // Right side
    circle(7, 7, x, y + 20);         // Lower center
}
void smallTree2()
{

//small tree 01

    glBegin(GL_QUADS);
    glColor3f(0.6, 0.275, 0);
    glVertex2d(114-102-10, 100-76);
    glVertex2d(114-102-10, 115-76);
    glVertex2d(119-102.5-10, 115-76);
    glVertex2d(119-102.5-10, 100-76);
    glEnd();



    //leaf
    glColor3f(0.212, 0.612, 0.145);
    circle(4, 5, 27-16-10, 41+76-76); //bashardho,lomba,x,y
    circle(3,4, 28.5-16-10, 44.5+76-76);   //+1.5
    circle(3,4, 31-16-10, 46.5+76-76);     //+2.5
    circle(4,5, 36-16-10, 41+76-76);       //+2.5
    circle(3,4, 33-16-10, 41+76-76);       //-3


    //small tree 02

    glBegin(GL_QUADS);
    glColor3f(0.6, 0.275, 0);
    glVertex2d(114-102-10+20, 100-76);
    glVertex2d(114-102-10+20, 115-76);
    glVertex2d(119-102.5-10+20, 115-76);
    glVertex2d(119-102.5-10+20, 100-76);
    glEnd();



    //leaf
    glColor3f(0.212, 0.612, 0.145);
    circle(4, 5, 27-16-10+20, 41+76-76); //bashardho,lomba,x,y
    circle(3,4, 28.5-16-10+20, 44.5+76-76);   //+1.5
    circle(3,4, 31-16-10+20, 46.5+76-76);     //+2.5
    circle(4,5, 36-16-10+20, 41+76-76);       //+2.5
    circle(3,4, 33-16-10+20, 41+76-76);       //-3


    //small tree 03

    glBegin(GL_QUADS);
    glColor3f(0.6, 0.275, 0);
    glVertex2d(114-102-10+20+20, 100-76);
    glVertex2d(114-102-10+20+20, 115-76);
    glVertex2d(119-102.5-10+20+20, 115-76);
    glVertex2d(119-102.5-10+20+20, 100-76);
    glEnd();

    //leaf
    glColor3f(0.212, 0.612, 0.145);
    circle(4, 5, 27-16-10+20+20, 41+76-76); //bashardho,lomba,x,y
    circle(3,4, 28.5-16-10+20+20, 44.5+76-76);   //+1.5
    circle(3,4, 31-16-10+20+20, 46.5+76-76);     //+2.5
    circle(4,5, 36-16-10+20+20, 41+76-76);       //+2.5
    circle(3,4, 33-16-10+20+20, 41+76-76);       //-3

}
void smallTree()
{
    //samll trangle tree

    //triangle tree 01
    //trunk
    glBegin(GL_QUADS);
    glColor3f(0.6, 0.275, 0);
    glVertex2d(30+100-16, 100-30);
    glVertex2d(30+100-16, 115-30);
    glVertex2d(34+100-16, 115-30);
    glVertex2d(34+100-16, 100-30);
    glEnd();

    //leaf
    //tree 1
    glBegin(GL_TRIANGLES);
    glColor3f(0.212, 0.612, 0.145);
    glVertex2d(85.5+31-84.5+84, 109-28);
    glVertex2d(79.5+31-84.5+84, 103-28);
    glVertex2d(91.5+31-84.5+84, 103-28);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3f(0.212, 0.612, 0.145);
    glVertex2d(85.5+31-.5, 112-27);
    glVertex2d(79.5+31-.5, 106-27);
    glVertex2d(91.5+31-.5, 106-27);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3f(0.212, 0.612, 0.145);
    glVertex2d(85.5+31-.5, 115-26);
    glVertex2d(79.5+31-.5, 109-26);
    glVertex2d(91.5+31-.5, 109-26);
    glEnd();


    //triangle tree 02
    //trunk
    glBegin(GL_QUADS);
    glColor3f(0.6, 0.275, 0);
    glVertex2d(30+100-16+20, 100-30);
    glVertex2d(30+100-16+20, 115-30);
    glVertex2d(34+100-16+20, 115-30);
    glVertex2d(34+100-16+20, 100-30);
    glEnd();

    //leaf
    //tree 1
    glBegin(GL_TRIANGLES);
    glColor3f(0.212, 0.612, 0.145);
    glVertex2d(85.5+31-84.5+84+20, 109-28);
    glVertex2d(79.5+31-84.5+84+20, 103-28);
    glVertex2d(91.5+31-84.5+84+20, 103-28);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3f(0.212, 0.612, 0.145);
    glVertex2d(85.5+31-.5+20, 112-27);
    glVertex2d(79.5+31-.5+20, 106-27);
    glVertex2d(91.5+31-.5+20, 106-27);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3f(0.212, 0.612, 0.145);
    glVertex2d(85.5+31-.5+20, 115-26);
    glVertex2d(79.5+31-.5+20, 109-26);
    glVertex2d(91.5+31-.5+20, 109-26);
    glEnd();



    //triangle tree 02
    //trunk
    glBegin(GL_QUADS);
    glColor3f(0.6, 0.275, 0);
    glVertex2d(30+100-16+20+20, 100-30);
    glVertex2d(30+100-16+20+20, 115-30);
    glVertex2d(34+100-16+20+20, 115-30);
    glVertex2d(34+100-16+20+20, 100-30);
    glEnd();

    //leaf
    //tree 1
    glBegin(GL_TRIANGLES);
    glColor3f(0.212, 0.612, 0.145);
    glVertex2d(85.5+31-84.5+84+20+20, 109-28);
    glVertex2d(79.5+31-84.5+84+20+20, 103-28);
    glVertex2d(91.5+31-84.5+84+20+20, 103-28);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3f(0.212, 0.612, 0.145);
    glVertex2d(85.5+31-.5+20+20, 112-27);
    glVertex2d(79.5+31-.5+20+20, 106-27);
    glVertex2d(91.5+31-.5+20+20, 106-27);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3f(0.212, 0.612, 0.145);
    glVertex2d(85.5+31-.5+20+20, 115-26);
    glVertex2d(79.5+31-.5+20+20, 109-26);
    glVertex2d(91.5+31-.5+20+20, 109-26);
    glEnd();

    //end
}

void school()
{
    float y = 0;
    glBegin(GL_QUADS);
    glColor3f(0.871, 0.835, 0.835);
    glVertex2d(124, 46 + y);
    glVertex2d(124, 66 + y);
    glVertex2d(154, 66 + y);
    glVertex2d(154, 46 + y);
    glEnd();

    // left
    glBegin(GL_TRIANGLES);
    glColor3f(0, 0, 0);
    glVertex2d(120, 71 + y);
    glVertex2d(113, 62 + y);
    glVertex2d(127, 62 + y);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3f(1, 0.792, 0.2);
    glVertex2d(120, 70 + y);
    glVertex2d(114, 62 + y);
    glVertex2d(126, 62 + y);
    glEnd();

    // right
    glBegin(GL_TRIANGLES);
    glColor3f(0, 0, 0);
    glVertex2d(120 + 38, 71 + y);
    glVertex2d(113 + 38, 62 + y);
    glVertex2d(127 + 38, 62 + y);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3f(1, 0.792, 0.2);
    glVertex2d(120 + 38, 70 + y);
    glVertex2d(114 + 38, 62 + y);
    glVertex2d(126 + 38, 62 + y);
    glEnd();

    // middle
    glBegin(GL_TRIANGLES);
    glColor3f(0.459, 0.459, 0.459);
    glVertex2d(120 + 19, 71 + 4 + y);
    glVertex2d(113 + 19, 62 + 4 + y);
    glVertex2d(127 + 19, 62 + 4 + y);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3f(1, 0.792, 0.2);
    glVertex2d(120 + 19, 70 + 4 + y);
    glVertex2d(114 + 19, 62 + 4 + y);
    glVertex2d(126 + 19, 62 + 4 + y);
    glEnd();

    // kalo box uporer dan er
    glBegin(GL_QUADS);
    glColor3f(0, 0, 0);
    glVertex2d(146, 66 + y);
    glVertex2d(142, 70 + y);
    glVertex2d(157.5, 70 + y);
    glVertex2d(154.5, 66 + y);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0, 0, 0);
    glVertex2d(146 - 22, 66 + y);
    glVertex2d(142 - 21.5, 70 + y);
    glVertex2d(157.5 - 21.5, 70 + y);
    glVertex2d(154.5 - 21.5, 66 + y);
    glEnd();

    // side er box left
    glBegin(GL_QUADS);
    glColor3f(0, 0, 0);
    glVertex2d(115, 46 + y);
    glVertex2d(115, 62 + y);
    glVertex2d(125, 62 + y);
    glVertex2d(125, 46 + y);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(1, 0.792, 0.2);
    glVertex2d(115.5, 46 + y);
    glVertex2d(115.5, 62 + y);
    glVertex2d(124.5, 62 + y);
    glVertex2d(124.5, 46 + y);
    glEnd();

    // side er box right
    glBegin(GL_QUADS);
    glColor3f(0, 0, 0);
    glVertex2d(114 + 39, 46 + y);
    glVertex2d(114 + 39, 62 + y);
    glVertex2d(124 + 39, 62 + y);
    glVertex2d(124 + 39, 46 + y);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(1, 0.792, 0.2);
    glVertex2d(114 + 39.5, 46 + y);
    glVertex2d(114 + 39.5, 62 + y);
    glVertex2d(124 + 38.5, 62 + y);
    glVertex2d(124 + 38.5, 46 + y);
    glEnd();

    // majher box outline
    glBegin(GL_QUADS);
    glColor3f(0, 0, 0);
    glVertex2d(128, 46 + y);
    glVertex2d(128, 65.5 + y);
    glVertex2d(150, 65.5 + y);
    glVertex2d(150, 46 + y);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0, 0, 0);
    glVertex2d(128.5, 46 + y);
    glVertex2d(128.5, 65 + y);
    glVertex2d(149.5, 65 + y);
    glVertex2d(149.5, 46 + y);
    glEnd();

    // majher box fill
    glBegin(GL_QUADS);
    glColor3f(0.459, 0.459, 0.459);
    glVertex2d(132, 46 + y);
    glVertex2d(132, 65 + y);
    glVertex2d(146, 65 + y);
    glVertex2d(146, 46 + y);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(1, 0.792, 0.2);
    glVertex2d(132.5, 46 + y);
    glVertex2d(132.5, 65 + y);
    glVertex2d(145.5, 65 + y);
    glVertex2d(145.5, 46 + y);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.239, 0.231, 0.212);
    glVertex2d(114, 40 + 2 + y);
    glVertex2d(114, 44 + 2 + y);
    glVertex2d(163 + 1, 44 + 2 + y);
    glVertex2d(163 + 1, 40 + 2 + y);
    glEnd();

    // windows
    for (int i = 0; i < 4; i++)
    {
        float xOffset = 0;
        if (i == 1) xOffset = 16;
        else if (i == 2) xOffset = 16 + 6;
        else if (i == 3) xOffset = 16 + 6 + 16;

        glBegin(GL_QUADS);
        glColor3f(1, 1, 1);
        glVertex2d(118 + xOffset, 56 + y);
        glVertex2d(118 + xOffset, 60 + y);
        glVertex2d(122 + xOffset, 60 + y);
        glVertex2d(122 + xOffset, 56 + y);
        glEnd();

        glBegin(GL_QUADS);
        glColor3f(1, 1, 1);
        glVertex2d(118 + xOffset, 56 - 6 + y);
        glVertex2d(118 + xOffset, 60 - 6 + y);
        glVertex2d(122 + xOffset, 60 - 6 + y);
        glVertex2d(122 + xOffset, 56 - 6 + y);
        glEnd();
    }

    // watch
    glColor3f(1, 0, 0);
    circle(2, 3, 139, 69 + y);
    glColor3f(1, 1, 1);
    circle(1.8, 2.6, 139, 69 + y);
    glColor3f(1, 0, 0);
    circle(0.2, 0.4, 139, 69 + y);

    glBegin(GL_QUADS);
    glColor3f(1, 0, 0);
    glVertex2d(138.7, 69 + y);
    glVertex2d(138.7, 71 + y);
    glVertex2d(139, 71 + y);
    glVertex2d(139, 69 + y);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(1, 0, 0);
    glVertex2d(138.7, 69 + y);
    glVertex2d(138.7, 69.5 + y);
    glVertex2d(140, 69.5 + y);
    glVertex2d(140, 69 + y);
    glEnd();
}


void flower()
{
    //center of the flower (circle)

    glColor3f(0.749, 0.176, 0);
    circle(2,2, 14, 80);


    glColor3f(0.749, 0.176, 0);
    circle(3, 2, 14, 80);

    glColor3f(1, 1, 0);
    circle(2, 2, 17, 81);

    glColor3f(1, 1, 0);
    circle(2, 2, 17, 79);

    glColor3f(1, 1, 0);
    circle(2, 2, 16, 77);

    glColor3f(1, 1, 0);
    circle(2, 2, 15, 77);

    glColor3f(1, 1, 0);
    circle(2, 2, 14, 76);

    glColor3f(1, 1, 0);
    circle(2, 2, 13, 76);

    glColor3f(1, 1, 0);
    circle(2, 2, 12, 77);

    glColor3f(1, 1, 0);
    circle(2, 2, 11, 78);

    glColor3f(1, 1, 0);
    circle(2, 2, 10, 79);

    glColor3f(1, 1, 0);
    circle(2, 2, 10, 80);

    glColor3f(1, 1, 0);
    circle(2, 2, 10, 81);

    glColor3f(1, 1, 0);
    circle(2, 2, 11, 82);

    glColor3f(1, 1, 0);
    circle(2, 2, 12, 83);

    glColor3f(1, 1, 0);
    circle(2, 2, 13, 84);

    glColor3f(1, 1, 0);
    circle(2, 2, 14, 83);

    glColor3f(1, 1, 0);
    circle(2, 2, 15, 83);

}


void stars()
{

    if (!nightMode)
        return;

    glColor3f(1, 1, 1);
    glPointSize(5.0);

    glBegin(GL_POINTS);

    glVertex2d(25, 150);
    glVertex2d(40, 155);

    glVertex2d(80, 150);
    glVertex2d(100, 145);

    glVertex2d(155, 155);
    glVertex2d(180, 140);

    // Additional stars
    glVertex2d(60, 160);
    glVertex2d(90, 160);
    glVertex2d(130, 140);
    glVertex2d(170, 160);
    glVertex2d(120, 150);

    glVertex2d(15, 145);
    glVertex2d(30, 160);
    glVertex2d(45, 155);

    glEnd();
}

float shift10 = 0.0f;
bool carMoving = true;
bool trafficLightVisible = false;

// Stopping control parameters:
const float targetShift = -50.0f;
const float stopZoneThreshold = 20.0f;

// Car drawing and movement:
void car()
{

    if (carMoving)
    {
        // Continuous movement update:
        shift10 -= 0.2f;  //speed.

        if (188 + shift10 < 0)
        {
            shift10 = 50;
        }
    }
    else
    {

        if (fabs(shift10 - targetShift) < stopZoneThreshold)
        {

            if (shift10 < targetShift)
                shift10 += 0.5f;
            else if (shift10 > targetShift)
                shift10 -= 0.5f;

            if (fabs(shift10 - targetShift) < 0.01f)
                shift10 = targetShift;
        }
        else
        {

            shift10 -= 0.5f;
            if (188 + shift10 < 0)
            {
                shift10 = 50;
            }
        }
    }

    //  Car 1 (Left to Right)
    glBegin(GL_QUADS);
    glColor3f(0.737, 0.733, 1);
    glVertex2d(172 + shift10, 96);
    glVertex2d(172 + shift10, 104);
    glVertex2d(188 + shift10, 104);
    glVertex2d(188 + shift10, 96);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(1, 0.247, 0);
    glVertex2d(168 + shift10, 96);
    glVertex2d(169 + shift10, 100);
    glVertex2d(172 + shift10, 100);
    glVertex2d(172 + shift10, 96);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(1, 0, 0);
    glVertex2d(169 + shift10, 100);
    glVertex2d(170 + shift10, 103);
    glVertex2d(172 + shift10, 103);
    glVertex2d(172 + shift10, 100);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.514, 0.639, 1);
    glVertex2d(169.5 + shift10, 100);
    glVertex2d(170.5 + shift10, 102.5);
    glVertex2d(172 + shift10, 102.5);
    glVertex2d(172 + shift10, 100);
    glEnd();

    // Wheels for Car 1
    glColor3f(0.039, 0.039, 0.039);
    circle(1.6, 3.2, 174 + shift10, 95);
    glColor3f(0.69, 0.69, 0.69);
    circle(1.2, 2.4, 174 + shift10, 95);
    glColor3f(0.039, 0.039, 0.039);
    circle(0.9, 1.8, 174 + shift10, 95);
    glColor3f(0.69, 0.69, 0.69);
    circle(0.6, 1.2, 174 + shift10, 95);

    glColor3f(0.039, 0.039, 0.039);
    circle(1.6, 3.2, 184 + shift10, 95);
    glColor3f(0.69, 0.69, 0.69);
    circle(1.2, 2.4, 184 + shift10, 95);
    glColor3f(0.039, 0.039, 0.039);
    circle(0.9, 1.8, 184 + shift10, 95);
    glColor3f(0.69, 0.69, 0.69);
    circle(0.6, 1.2, 184 + shift10, 95);

    //Car 2 (Right to Left)
    float car2Shift = -shift10; // Car 2 moves  opposite direction

    glBegin(GL_QUADS);
    glColor3f(0.012, 0, 1);
    glVertex2d(20 + car2Shift, 84);
    glVertex2d(20 + car2Shift, 90);
    glVertex2d(32 + car2Shift, 90);
    glVertex2d(32 + car2Shift, 84);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.012, 0, 1);
    glVertex2d(22 + car2Shift, 88);
    glVertex2d(22 + car2Shift, 94);
    glVertex2d(30 + car2Shift, 94);
    glVertex2d(30 + car2Shift, 88);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.737, 0.733, 1);
    glVertex2d(23 + car2Shift, 95);
    glVertex2d(23 + car2Shift, 93);
    glVertex2d(29 + car2Shift, 93);
    glVertex2d(29 + car2Shift, 95);
    glEnd();

    glBegin(GL_QUADS);
    glColor3f(0.271, 0.271, 0.271);
    glVertex2d(25.5 + car2Shift, 89);
    glVertex2d(25.5 + car2Shift, 94);
    glVertex2d(26 + car2Shift, 94);
    glVertex2d(26 + car2Shift, 89);
    glEnd();

    // Wheels for Car 2
    float wheelX1 = 174 + 2 - 154 + car2Shift;
    float wheelX2 = 184 - 2 - 152 + car2Shift;
    float wheelY = 85;

    glColor3f(0.039, 0.039, 0.039);
    circle(1.6, 3.2, wheelX1, wheelY);
    glColor3f(0.69, 0.69, 0.69);
    circle(1.2, 2.4, wheelX1, wheelY);
    glColor3f(0.039, 0.039, 0.039);
    circle(0.9, 1.8, wheelX1, wheelY);
    glColor3f(0.69, 0.69, 0.69);
    circle(0.6, 1.2, wheelX1, wheelY);

    glColor3f(0.039, 0.039, 0.039);
    circle(1.6, 3.2, wheelX2, wheelY);
    glColor3f(0.69, 0.69, 0.69);
    circle(1.2, 2.4, wheelX2, wheelY);
    glColor3f(0.039, 0.039, 0.039);
    circle(0.9, 1.8, wheelX2, wheelY);
    glColor3f(0.69, 0.69, 0.69);
    circle(0.6, 1.2, wheelX2, wheelY);
}


void traficlight()
{
    //  traffic light box
    glBegin(GL_QUADS);
    if (trafficLightVisible)
    {
        glColor3f(1, 0, 0);  // Red light
    }
    else
    {
        glColor3f(0.576, 0.98, 0.565);
    }
    glVertex2d(85, 86);
    glVertex2d(85, 96);
    glVertex2d(90, 96);
    glVertex2d(90, 86);
    glEnd();

    // Draw the green light bulb )
    if (!trafficLightVisible)
    {
        glColor3f(0.576, 0.98, 0.565);
    }
    else
    {
        glColor3f(1, 1, 1);
    }
    //circle(1, 2, 87.5, 88.5);
}


void display(void)
{

    sky();
    sun();
    train();
    road();
    box1();
    // box2();
    clouds();
    box3();
    hospital();
    windmill2();
    bgBuilding();
    windmill1();
    building();
    bighouse();
    skytower();
    skytowerset();
    threeTree(),
    car();
    tree();
    tree21();
    tree2();
    tree3();
    tree4();
    tree5();
    tree6();
    tree7();
    tree8();
    tree9();
    tree10();
    tree11();
    tree12();
    tree13();
    tree14();
    tree15();
    tree16();
    tree17();
    smallTree();
    rail_line();
    drawTrain();
    bird();

    fench();
    fench2();
    flower();
    //sunflower();
    school();
    traficlight();
    stars();
    rain();

    glFlush();
    glutSwapBuffers();

}

void keyboard(unsigned char key, int x, int y)
{
    switch (key)
    {
    case 'b':
    case 'B':
        boatMoving = !boatMoving;
        break;

    case 'r':
    case 'R':
        carMoving = false; // Stop cars
        trafficLightVisible = true;
        break;

    case 'g':
    case 'G':
        carMoving = true; // Resume cars
        trafficLightVisible = false;
        break;


    case 'q':
    case 'Q':
        shipMoving = !shipMoving;
        break;

    case 'j':
    case 'J':
        bird_flying = true;
        break;

    case 'k':
    case 'K':
        bird_flying = false;
        break;

    case 's':
    case 'S':
        isRaining = true;  // Start the rain when 's' is pressed
        break;

    case 'c':
    case 'C':
        isRaining = false;  // Stop the rain when 'c' is pressed
        break;

    case 'n':
    case 'N':
        nightMode = !nightMode; // Toggle night mode when 'n' is pressed
        break;

    default:
        break;
    }

    glutPostRedisplay();  // Redraw the scene
}
void specialKeyboard(int key, int x, int y)
{
    // Movement control for the boat (if boatMoving is true)
    if (boatMoving)
    {
        switch (key)
        {
        case GLUT_KEY_UP:
            boatY += 1;  // Move boat up
            break;
        case GLUT_KEY_DOWN:
            boatY -= 1;  // Move boat down
            break;
        case GLUT_KEY_LEFT:
            boatX -= 1;  // Move boat left
            break;
        case GLUT_KEY_RIGHT:
            boatX += 1;  // Move boat right
            break;
        default:
            break;
        }
    }

    // Movement control for the ship (if shipMoving is true)
    if (shipMoving)
    {
        switch (key)
        {
        case GLUT_KEY_UP:
            shipY += 1;  // Move ship up
            break;
        case GLUT_KEY_DOWN:
            shipY -= 1;  // Move ship down
            break;
        case GLUT_KEY_LEFT:
            shipX -= 1;  // Move ship left
            break;
        case GLUT_KEY_RIGHT:
            shipX += 1;  // Move ship right
            break;
        default:
            break;
        }
    }

    glutPostRedisplay();  // Redraw the scene
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(1000, 600);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("A Moving Boat");
    init();
    glutDisplayFunc(display);
    glutIdleFunc(display);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeyboard);
    glutTimerFunc(30, update_clouds, 0);

    glutTimerFunc(0, updateBird, 0);

    // Initialize random positions for raindrops
    for (int i = 0; i < MAX_RAIN; i++)
    {
        rainX[i] = rand() % 200;
        rainY[i] = rand() % 160 + 160;
        rainSpeed[i] = (rand() % 3 + 1) * 0.5f;
    }
    glutMainLoop();
    return 0;
}
