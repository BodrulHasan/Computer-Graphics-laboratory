#include<GL/gl.h>
#include<GL/glu.h>
#include<GL/glut.h>
#include<stdio.h>
#include<math.h>

void display();
void reshape(int,int);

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
    glutCreateWindow("squadFish");
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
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

    glPushMatrix();
    glTranslatef(4.7,0,0);
    glRotatef(90,0,0,1);
    drawTriangle(1,0,0);

    glPopMatrix();

    glPushMatrix();
    glTranslatef(-1,0,1);
    drawCircle(3.5,200,0.1,.2,.9);

    glPopMatrix();

    glPushMatrix();
    glTranslatef(-2.5,2,1);
    drawCircle(.5,200,0.1,.2,.1);

    glPopMatrix();



    glPushMatrix();
    glTranslatef(0,-1.5,0);
    glScalef(0.4,0.4,0);
    glRotatef(90,0,0,1);
    drawTriangle(1,0,0);

    glPopMatrix();


    glutSwapBuffers();

}
void reshape(int x,int y)
{
    glViewport(0,0,x,y);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-10,10,-10,10);
    glMatrixMode(GL_MODELVIEW);
}
