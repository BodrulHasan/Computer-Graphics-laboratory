#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#include <math.h>

void display();
void reshape(int, int);
void timer(int);

int activeLight = 0;

void init()
{
    glClearColor(0.2, 0.3, 0.8, 1.0);
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE);
    glutInitWindowPosition(200, 100);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Traffic light");

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutTimerFunc(0, timer, 0);

    init();
    glutMainLoop();
}

void drawAxis()
{
    glLineWidth(3.0f);
    glBegin(GL_LINE_LOOP);
    glColor3f(0.1, 0.1, 0.1);

    glVertex2f(-15, -15);
    glVertex2f(15, -15);
    glVertex2f(15, 15);
    glVertex2f(-15, 15);

    glEnd();
}

void drawCircle(float centerX, float centerY, float radius,
                float r, float g, float b)
{
    glColor3f(r, g, b);
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(centerX, centerY);

    for (int i = 0; i <= 360; i++)
    {
        float theta = i * 2.0f * 3.1416f / 360;
        float x = centerX + radius * cos(theta);
        float y = centerY + radius * sin(theta);
        glVertex2f(x, y);
    }

    glEnd();
}

void timer(int value)
{
    activeLight = (activeLight + 1) % 3;
    glutPostRedisplay();
    glutTimerFunc(1000, timer, 0);
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    glPushMatrix();
    glColor3f(0.15f, 0.15f, 0.15f);

    glBegin(GL_QUADS);
        glVertex2f(-3.0f, 8.0f);
        glVertex2f(3.0f, 8.0f);
        glVertex2f(3.0f, -8.0f);
        glVertex2f(-3.0f, -8.0f);
    glEnd();

    glBegin(GL_QUADS);
        glVertex2f(-0.8f, -8.0f);
        glVertex2f(0.8f, -8.0f);
        glVertex2f(0.8f, -13.0f);
        glVertex2f(-0.8f, -13.0f);

        glVertex2f(-4.0f, -13.0f);
        glVertex2f(4.0f, -13.0f);
        glVertex2f(4.0f, -14.0f);
        glVertex2f(-4.0f, -14.0f);
    glEnd();
    glPopMatrix();

    glPushMatrix();

    if (activeLight == 0)
        drawCircle(0.0f, 5.0f, 1.8f, 1.0f, 0.0f, 0.0f);
    else
        drawCircle(0.0f, 5.0f, 1.8f, 0.25f, 0.0f, 0.0f);

    if (activeLight == 1)
        drawCircle(0.0f, 0.0f, 1.8f, 1.0f, 1.0f, 0.0f);
    else
        drawCircle(0.0f, 0.0f, 1.8f, 0.25f, 0.25f, 0.0f);

    if (activeLight == 2)
        drawCircle(0.0f, -5.0f, 1.8f, 0.0f, 1.0f, 0.0f);
    else
        drawCircle(0.0f, -5.0f, 1.8f, 0.0f, 0.25f, 0.0f);

    glPopMatrix();

    glPushMatrix();
    drawAxis();
    glPopMatrix();

    glutSwapBuffers();
}

void reshape(int x, int y)
{
    glViewport(0, 0, x, y);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-20, 20, -20, 20);
    glMatrixMode(GL_MODELVIEW);
}