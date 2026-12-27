#include<GL/gl.h>
#include<GL/glu.h>
#include<GL/glut.h>
#include<stdio.h>
#include<math.h>

void display();
void reshape(int,int);
void timer(int);

float step = 0.3f;
float x = -6;
float y = -6;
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
    glutCreateWindow("RTC_ROUND");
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
    drawCircle(4,100,.1,.5,.5);

    glPushMatrix();
    glTranslatef(0,2,1);;
    glScalef(1.2,2,0);
    glRotatef(180,0,0,1);
    drawTriangle(.0,1,.0);
    glPopMatrix();


    glPushMatrix();
    glScalef(1.3,1.3,0);
    drawSquare(1,1,1);
    glPopMatrix();

    glPopMatrix();

    glutSwapBuffers();

}
void timer(int value)
{
    if (side==1)
    {
        x+=step;
        if(x>=6)
        {
            x=6;
            side=2;
        }
    }
    else if (side==2)
    {
        y+=step;
        if(y>=6)
        {
            y=6;
            side=3;
        }
    }
    else if (side ==3)
    {
        x-=step;
        if(x<=-6)
        {
            x=-6;
            side=4;
        }
    }
    else if (side ==4)
    {
        y-=step;
        if(y<=-6)
        {
            y=-6;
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
