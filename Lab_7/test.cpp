#include<GL/gl.h>
#include<GL/glu.h>
#include<GL/glut.h>
#include<math.h>
void display();
void reshape(int,int);

void init(){

glClearColor(.2,.3,.8,1.0);

}

int main(int argc,char ** argv){

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_RGB|GLUT_DOUBLE);
    glutInitWindowPosition(200,100);

    glutInitWindowSize(500,500);
    glutCreateWindow("Traffic light");
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);


    init();

    glutMainLoop();

}

void drawAxis()
{
    glBegin(GL_LINE_LOOP);
    glColor3f(0.1,0.1,0.1);

    glVertex2f(-15,-15);
    glVertex2f(15,-15);
    glVertex2f(15,15);
    glVertex2f(-15,15);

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

void display(){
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

        glColor3f(0.15f, 0.15f, 0.15f);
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



    drawCircle(0.0f, 5.0f, 1.8f, 1.0f, 0.0f, 0.0f);

     drawCircle(0.0f, 0.0f, 1.8f, 1.0f, 1.0f, 0.0f);
    drawCircle(0.0f, -5.0f, 1.8f, 0.0f, 1.0f, 0.0f);
    glPopMatrix();

    glPushMatrix();
    drawAxis();
    glPopMatrix();


    glutSwapBuffers();
}

void reshape(int x, int y){
glViewport(0,0,x,y);
glMatrixMode(GL_PROJECTION);
glLoadIdentity();
gluOrtho2D(-20,20,-20,20);
glMatrixMode(GL_MODELVIEW);

}

