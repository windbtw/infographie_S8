#include <cstdlib>
#include <algorithm>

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

bool swap = true;

// function called everytime the windows is refreshed
void display()
{
    // clear window
    glClear(GL_COLOR_BUFFER_BIT);

    // draw scene
    if (swap) {
        glutWireTeapot(0.5); 
    } else {
        glutWireSphere(1, 30, 30);
    }

    // flush drawing routines to the window
    glFlush();
}

// Function called everytime a key is pressed
void key(unsigned char key, int, int)
{
    switch(key)
    {
        // the 'esc' key
        case 27:
        // the 'q' key
        case 'q': exit(EXIT_SUCCESS); break;
        case 'w': swap = !swap;
        default: break;
    }
    glutPostRedisplay();
}

// Function called every time the main window is resized

void reshape(int width, int height)
{
    int size = (width < height) ? width : height;
    int xOffset = (width - size) / 2;
    int yOffset = (height - size) / 2;
    glViewport(xOffset, yOffset, size, size);
}


// Main routine
int main(int argc, char* argv[])
{
    // initialize GLUT, using any commandline parameters passed to the
    //   program
    glutInit(&argc, argv);

    // setup the size, position, and display mode for new windows
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(0, 0);
    glutInitDisplayMode(GLUT_RGB);

    // create and set up a window
    glutCreateWindow("Hello, teapot!");

    // Set up the callback functions:
    // for display
    glutDisplayFunc(display);
    // for the keyboard
    glutKeyboardFunc(key);
    // for reshaping
    glutReshapeFunc(reshape);

    // define the projection transformation
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60,1,1,10);
    // define the viewing transformation
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    // si on met -1 sur le y du up, on fait une rotation
    // de 180 degrés sur l'axe y
    // gluLookAt(0.0,2.2,0.0,0.0,0.0,0.0,1.0,0.0,0.0); pour le (a)
    gluLookAt(0.0,0.0,-2.2,0.0,0.0,0.0,1.0,1.0,0.0);

    // tell GLUT to wait for events
    glutMainLoop();
}
