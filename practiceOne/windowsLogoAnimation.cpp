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

void init()
{
    glClearColor(0.0,0.0,0.0,1.0);  //background color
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

void timer(int value)
{
    if (change >= 8)
    {
        state = -1;
    }
    else if (change <= -8)
    {
        state = 1;
    }
    change += state * step;
    printf("%f\n",change);

    glutPostRedisplay();
    glutTimerFunc(1000 / 60, timer, 0);
}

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
    glTranslatef(change+-1.09,change+1.09,0);
    drawSquare(1,0,0);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(change+-1.09,change+-1.09,0);
    drawSquare(0,1,0);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(change+1.09,change+1.09,0);
    drawSquare(0,0,1);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(change+1.09,change+-1.09,0);
    drawSquare(0,1,1);
    glPopMatrix();

    glPushMatrix();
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

