#include<GL/gl.h>
#include<GL/glu.h>
#include<GL/glut.h>
#include<stdio.h>
#include<math.h>

void display();
void reshape(int,int);
void timer(int);

float step = 0.03f;
float change = 0.0;
int state = 1;

#define PI 3.14159265
void init()
{
    glClearColor(0.0,0.0,0.0,1.0);
}

int main(int argc, char**argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE);
    glutInitWindowPosition(200,100);
    glutInitWindowSize(500,500);
    glutCreateWindow("Window 1");
    glutDisplayFunc(display);
    glutTimerFunc(0, timer, 0);

    glutReshapeFunc(reshape);
    init();

    glutMainLoop();
}

void drawSquare(float r, float g, float b)
{
    glBegin(GL_QUADS);
    glColor3f(r,g,b);
    glVertex2f(-1,1);
    glVertex2f(-1,-1);
    glVertex2f(1,-1);
    glVertex2f(1,1);
    glEnd();
}
// void drawTriangle()
// {
//     glBegin(GL_TRIANGLES);
//     glColor3f(0.0,0.0,0.7);
//     glVertex2f(0,0.5);
//     glVertex2f(-2,1);
//     glVertex2f(2,1);
//     glEnd();
// }

// void drawCircle(float radius, int segments, float r, float g, float b)
// {
//     glBegin(GL_POLYGON);
//     glColor3f(r,g,b);
//     for(int i = 0; i < segments; i++)
//     {
//         float theta = 2.0 * PI * i / segments;
//         float x = radius * cos(theta);
//         float y = radius * sin(theta);
//         glVertex2f(x, y);
//     }
//     glEnd();
// }

void drawVertex (){
    
    glBegin(GL_LINES);

        glColor3f(0.0, .1, .71);

        glVertex2d(0 , 10);
        glVertex2d(0, -10);
        glVertex2d(10 , 0);
        glVertex2d(-10, 0);

    glEnd();

};

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    glPushMatrix();
    glTranslatef(change,change,0);
    drawSquare(1,0,0);

    glPopMatrix();
    drawVertex();
    glPopMatrix();

    glutSwapBuffers();
}

void reshape(int w, int h)
{
    glViewport(0,0,(GLsizei)w,(GLsizei)h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-10,10,-10,10);
    glMatrixMode(GL_MODELVIEW);
}

void timer(int value)
{
    if (change >= 9)
    {
        state = -1;
    }
    else if (change <= -9)
    {
        state = 1;
    }
    change += state * step;
    printf("%f\n",change);

    glutPostRedisplay();
    glutTimerFunc(1000 / 60, timer, 0);
}
