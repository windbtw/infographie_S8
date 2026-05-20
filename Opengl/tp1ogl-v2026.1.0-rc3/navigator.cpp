#include <cstdlib>
#include <algorithm>
#include <cmath>
// for mac osx
#ifdef __APPLE__
#include <GLUT/glut.h>
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>
#else
// only for windows
#ifdef _WIN32
#include <windows.h>
#endif
// for windows and linux
#include <GL/freeglut.h>
#include <GL/gl.h>
#include <GL/glu.h>
#endif

#include <iostream>
using namespace std;

float x = 0.0;
float y = 0.0;
float z = 0.0;
float rotatey = 0.0;
float rotatex = 0.0;

void display()
{
    // clear window
    glClear(GL_COLOR_BUFFER_BIT);

    // set current matrix as GL_MODELVIEW
    glMatrixMode(GL_MODELVIEW);

    double rotatexrad = rotatex * 3.14 / 180.0;
    double rotateyrad = rotatey * 3.14 / 180.0;

    double lx = sin(rotateyrad) * cos(rotatexrad);
    double ly = sin(rotatexrad);
    double lz = -cos(rotateyrad) * cos(rotatexrad);
    // draw scene
    glLoadIdentity();
    gluLookAt(x, y, z+5.0, x+lx, y+ly, z+5.0+lz, .0, 1., .0);
    // add a copy of the curr. matrix to the stack
    glPushMatrix();

        glPushMatrix();
            // translate by -3 on the z
            glTranslatef(.0f, .0f, -3.f);
            // set drawing color to red
            glColor3f(1.0f, 0.0f, 0.0f);
            // middle red teapot
            glutWireTeapot(1);
            // translate by 2 on the y
            glTranslatef(.0f, 2.f, .0f);
            // set drawing color to green
            glColor3f(.0f, 1.0f, .0f);
            // rotate 90 deg around x
            glRotatef(90.f, 1.0f, 0.0f, 0.0f);
            // top green teapot
            glutWireTeapot(1);
        // pop the current matrix
        glPopMatrix();

        // translate -2 on y and -1 on z
        glTranslatef(.0f, -2.f, -1.f);
        // set drawing color to blue
        glColor3f(.0f, .0f, 1.f);
        // bottom blue teapot
        glutWireTeapot(1);

    // pop the current matrix
    glPopMatrix();

    // flush drawing routines to the window
    glFlush();
}

// Function called everytime a key is pressed
void key(unsigned char key, int, int)
{
    switch(key)
    {
        case 27: exit(EXIT_SUCCESS); break;
        case 'm': exit(EXIT_SUCCESS); break;
        case 'd' : x = x + 1.0; break;
        case 'w' : y = y - 1.0; break;
        case 'q' : x = x - 1.0; break;
        case 'a' : y = y + 1.0; break;
        case 's' : z = z + 1.0; break;
        case 'z' : z = z - 1.0;  break;
        default: break;
    }
    glutPostRedisplay();
}
void special(int key, int x, int y) // Note: key est généralement un int pour glutSpecialFunc
{
    switch(key)
    {
        case GLUT_KEY_UP:
            rotatex = rotatex + 1.0;
            break;

        case GLUT_KEY_DOWN:
            rotatex = rotatex - 1.0;
            break;

        case GLUT_KEY_LEFT:
            rotatey = rotatey - 1.0;
            break;

        case GLUT_KEY_RIGHT:
            rotatey = rotatey + 1.0;
            break;
        default: 
            break;
    }
    glutPostRedisplay(); // Demande de rafraîchir l'affichage après l'action
}

void reshape(int width, int height)
{
    // define the viewport transformation
    glViewport(0, 0, width, height);
}

int main(int argc, char* argv[])
{
    // initialize GLUT, using any commandline parameters passed to the program
    glutInit(&argc, argv);

    // setup the size, position, and display mode for new windows
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(0, 0);
    glutInitDisplayMode(GLUT_RGB);

    // create and set up a window
    glutCreateWindow("hello, teapot!");
    // Set up the callback functions
    // for display
    glutDisplayFunc(display);
    // for the keyboard
    glutKeyboardFunc(key);
    glutSpecialFunc(special);
    // for reshaping
    glutReshapeFunc(reshape);

    // define the projection transformation
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60, 1, 1, 10);

    // define the viewing transformation
    glMatrixMode(GL_MODELVIEW);
    // glLoadIdentity();

    // tell GLUT to wait for events
    glutMainLoop();
}
