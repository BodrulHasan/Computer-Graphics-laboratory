#include<GL/gl.h>
#include<GL/glu.h>
#include<GL/glut.h>
#include<stdio.h>
#include<math.h>

void display();
void reshape(int,int);
void timer(int);

float step = 0.3f;
float x = 7;
float y = 7;
int state = 1;
int side =1;

void init()
{
    glClearColor(0.5,0.9,1.0,1.0);
}

int main (int argc, char ** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB|GLUT_DOUBLE);
    glutInitWindowPosition(200,100);
    glutInitWindowSize(500,500);
    glutCreateWindow("RTC_ZIKZAK");
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutTimerFunc(0,timer,0);
    init();
    glutMainLoop();

}
void drawAxis()
{
    glBegin(GL_LINES);
    glColor3f(.1,.1,.1);
    glVertex2d(-10,0);
    glVertex2d(10,0);
    glVertex2d(0,10);
    glVertex2d(0,-10);
    glEnd();
}
void drawTriangle(float r,float g,float b)
{
    glBegin(GL_TRIANGLES);
    glColor3f(r,g,b);
    glVertex2d(-3,0);
    glVertex2d(3,0);
    glVertex2d(0,3);

    glEnd();
}
void drawSquare(float r,float g,float b)
{

    glBegin(GL_QUADS);

    glColor3f(r,g,b);
    glVertex2d(-1,1);
    glVertex2d(-1,-1);
    glVertex2d(1,-1);
    glVertex2d(1,1);

    glEnd();
}
void drawCircle(float radius,int num_of_seg,float r, float g, float b)
{
    //glBegin(GL_LINE_LOOP);
    glBegin(GL_TRIANGLE_FAN);
    glColor3f(r,g,b);
    float a=((2*3.1416)/num_of_seg);

    for (int i=1; i<=num_of_seg; i++)
    {
        float x = radius*cos(i*a);
        float y = radius*sin(i*a);
        glVertex2d(x,y);
    }
    glEnd();
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    //drawAxis();

    glPushMatrix();
    glTranslatef(x,y,0);

    glPushMatrix();
    glScalef(3,3,0);
    drawSquare(.01,.1,.5);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0,2,0);
    glScalef(0.8,1.5,0);
    glRotatef(180,0,0,0);
    drawTriangle(1,0,0);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0,0.5,0);
    drawCircle(1,100,.1,0,.1);
    glPopMatrix();

    glPopMatrix();

    glutSwapBuffers();

}
void timer(int value)
{
    if (side==1)
    {
        x-=step;
        y-=step;
        if(x<=-7)
        {
            x=-7;
            y=-7;
            side=2;
        }
    }
    else if (side==2)
    {
        x+=step;
        if(x>=7)
        {
            x=7;

            side=3;
        }
    }
    else if (side ==3)
    {
        y+=step;
        x-=step;
        if(y>=7)
        {
            y=7;
            x=-7;
            side=4;
        }
    }
    else if (side ==4)
    {
        x+=step;
        if(x>=7)
        {
            x=7;
            side=1;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(1000/60,timer,0);
}
void reshape(int x,int y)
{
    glViewport(0,0,x,y);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-10,10,-10,10);
    glMatrixMode(GL_MODELVIEW);
}
