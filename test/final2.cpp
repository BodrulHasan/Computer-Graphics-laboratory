#include <GL/glut.h>
#include <cmath>

float t = 0.0f;
const float speed = 0.003f;

void getPosition(float &x, float &y)
{
    float p = t * 3.0f;
    int side = static_cast<int>(p);
    float u = p - side;

    // Left -> 90-degree up -> Right-bottom
    const float px[3] = {-0.65f, -0.65f, 0.65f};
    const float py[3] = {-0.45f, 0.45f, -0.45f};

    int a = side % 3;
    int b = (a + 1) % 3;

    x = px[a] + (px[b] - px[a]) * u;
    y = py[a] + (py[b] - py[a]) * u;
}

void drawObject()
{
    // House body
    glColor3f(0.55f, 0.90f, 0.05f);
    glBegin(GL_QUADS);
        glVertex2f(-0.23f, -0.20f);
        glVertex2f(0.23f, -0.20f);
        glVertex2f(0.23f, 0.17f);
        glVertex2f(-0.23f, 0.17f);
    glEnd();

    // Roof
    glColor3f(0.72f, 0.48f, 0.25f);
    glBegin(GL_TRIANGLES);
        glVertex2f(-0.28f, 0.15f);
        glVertex2f(0.28f, 0.15f);
        glVertex2f(0.0f, 0.55f);
    glEnd();

    // Window
    glColor3f(0.0f, 0.75f, 0.85f);
    glBegin(GL_QUADS);
        glVertex2f(-0.07f, -0.20f);
        glVertex2f(0.07f, -0.20f);
        glVertex2f(0.07f, 0.02f);
        glVertex2f(-0.07f, 0.02f);
    glEnd();

    // Round window
    glColor3f(0.85f, 0.95f, 0.95f);
    glBegin(GL_TRIANGLE_FAN);
        glVertex2f(0.0f, 0.32f);

        for (int i = 0; i <= 40; i++)
        {
            float angle = 2.0f * 3.1415926f * i / 40;
            glVertex2f(
                0.075f * cos(angle),
                0.32f + 0.075f * sin(angle)
            );
        }
    glEnd();
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    float x, y;
    getPosition(x, y);

    glPushMatrix();
    glTranslatef(x, y, 0.0f);
    drawObject();
    glPopMatrix();

    glutSwapBuffers();
}

void update(int value)
{
    t += speed;

    if (t >= 1.0f)
        t -= 1.0f;

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

void init()
{
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-1.0, 1.0, -1.0, 1.0);

    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(700, 600);
    glutCreateWindow("Left to 90 Degree Up");

    init();
    glutDisplayFunc(display);
    glutTimerFunc(0, update, 0);

    glutMainLoop();
    return 0;
}