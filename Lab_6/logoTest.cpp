
#include<GL/gl.h>
#include<GL/glu.h>
#include<GL/glut.h>
#include<stdio.h>
#include<math.h>

void display();
void reshape(int,int);
void timer(int);

float step = 0.10f;
float x = -6.5;
float y = -6.5;

int state = 1;

void init()
{
    glClearColor(0.5,0.9,1.0,1.0);
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE);
    glutInitWindowPosition(200,100);
    glutInitWindowSize(500,500);
    glutCreateWindow("Circle Diagonally Movement");

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutTimerFunc(0,timer,0);

    init();
    glutMainLoop();

    return 0;
}

void drawAxis()
{
    glBegin(GL_LINE_LOOP);
    glColor3f(0.1,0.1,0.1);

    glVertex2f(-9,-9);
    glVertex2f(9,-9);
    glVertex2f(9,9);
    glVertex2f(-9,9);

    glEnd();
}

void drawCircal(float radius,int num_of_seg,
                float r,float g,float b)
{
    glBegin(GL_TRIANGLE_FAN);
    glColor3f(r,g,b);

    glVertex2f(0,0);

    float a = (2*3.1416)/num_of_seg;

    for(int i=0; i<=num_of_seg; i++)
    {
        float cx = radius*cos(i*a);
        float cy = radius*sin(i*a);

        glVertex2f(cx,cy);
    }

    glEnd();
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    drawAxis();

    glPushMatrix();

    glTranslated(x,y,0);
    glScalef(1.5,1.5,1);

    drawCircal(0.5,360,1.0,0.0,0.0);

    glPopMatrix();

    glutSwapBuffers();
}

void timer(int value)
{
    if(state == 1)
    {
        x += step;

        if(x >= 6.5)
        {
            x = 6.5;
            state = 2;
        }
    }
    else if(state == 2)
    {
        x -= step;
        y += step;

        if(x <= -6.5)
        {
            x = -6.5;
            y = 6.5;
            state = 3;
        }
    }
    else if(state == 3)
    {
        x += step;

        if(x >= 6.5)
        {
            x = 6.5;
            state = 4;
        }
    }
    else if(state == 4)
    {
        x -= step;
        y -= step;

        if(x <= -6.5)
        {
            x = -6.5;
            y = -6.5;
            state = 1;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(1000/60,timer,0);
}

void reshape(int w,int h)
{
    glViewport(0,0,w,h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluOrtho2D(-10,10,-10,10);

    glMatrixMode(GL_MODELVIEW);
}
