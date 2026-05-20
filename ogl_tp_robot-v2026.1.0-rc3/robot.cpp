
#include <cstdlib>
#include <iostream>
#include <cmath>
#include <algorithm>

// for mac osx
#ifdef __APPLE__
#include <OpenGL/gl.h>
#include <OpenGL/glu.h>
#include <GLUT/glut.h>
#else
// only for windows
#ifdef _WIN32
#include <windows.h>
#endif
// for windows and linux
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/freeglut.h>

#endif


// Global variables to animate the robotic arm
float angle1 = .0f;
float angle2 = .0f;

// Global variables to rotate the arm as a whole
float robotAngleX = .0f;
float robotAngleY = .0f;

float pincerOffset = 0.0f;
constexpr float pincer_max  = 0.35f;
constexpr float pincer_step = 0.05f;

constexpr float angle_step = 5.f;
constexpr float angle_max = 360.f;

float bras2AngleX = .0f;
float bras3AngleX = .0f;
/**
 * Function that draws the reference system (three lines along the x, y, z axis)
 */
void drawReferenceSystem()
{
    //**********************************
    // set the line width to 3.0
    //**********************************
    glLineWidth(3.0f);

    //**********************************
    // Draw three lines along the x, y, z axis to represent the reference system
    // Use red for the x-axis, green for the y-axis and blue for the z-axis
    //**********************************

    glBegin(GL_LINES);
        glColor3f(0,0,1); //red
        glVertex3f(0,0,1);
        glVertex3f(0,0,0);
        glColor3f(1,0,0); //green
        glVertex3f(0,0,0);
        glVertex3f(1,0,0);
        glColor3f(0,1,0); //blue
        glVertex3f(0,0,0);
        glVertex3f(0,1,0);
    glEnd();
    

    //**********************************
    // reset the drawing color to white
    //**********************************

    glColor3f(1,1,1);

    //**********************************
    // reset the line width to 1.0
    //**********************************

    glLineWidth(1.0);

}


void drawPincers()
{
    glColor3f(1.0f, 1.0f, 1.0f);

    // horizontal base rectangle (fixed palm)
    glPushMatrix();
        glScalef(1.0f, 0.1f, 0.4f);
        glutWireCube(1.0);
    glPopMatrix();

    // left claw
    glPushMatrix();
        glTranslatef(-(0.25f + pincerOffset), 0.3f, 0.0f);
        glScalef(0.2f, 0.6f, 0.4f);
        glutWireCube(1.0);
    glPopMatrix();

    // right claw
    glPushMatrix();
        glTranslatef( (0.25f + pincerOffset), 0.3f, 0.0f);
        glScalef(0.2f, 0.6f, 0.4f);
        glutWireCube(1.0);
    glPopMatrix();

}

/**
 * Function that draws a single joint of the robotic arm
 */
void drawJoint()
{
    // first draw the reference system
    drawReferenceSystem();

    // Draw the joint as a parallelepiped (a cube scaled on the y-axis)
    
    
    //**********************************
    // Bring the cube "up" so that the bottom face is on the xz plane
    glPushMatrix();
    //**********************************
    glTranslatef(.0f, 1.0f, 0.f);

    //**********************************
    // draw the scaled cube. Remember that the scaling has to be only
    // on the local reference system, hence we need to get a local copy
    // of the modelview matrix...
    //*********************************
        glScalef(1.0, 2.0, 1.0);
        glutWireCube(1.0);
        glScalef(1.0, 1.0, 1.0);
    glPopMatrix();




}

/**
 * Function that draws the robot as three parallelepipeds
 */
void drawRobot()
{
    glPushMatrix();
        drawJoint();

        // Déplacement au sommet du premier bras (hauteur 2.0)
        glTranslatef(0.0f, 2.0f, 0.0f);
        glRotatef(bras2AngleX, 1.0f, 0.0f, 0.0f);
        drawJoint();

        // Déplacement au sommet du second bras
        glTranslatef(0.0f, 2.0f, 0.0f);
        glRotatef(bras3AngleX, 1.0f, 0.0f, 0.0f);
        drawJoint();

        glTranslatef(0.0f, 2.0f, 0.0f);
        drawPincers();
    glPopMatrix();

}


/**
 * Function that handles the display callback (drawing routine)
 */
void display()
{
    // clear the window
    glClear(GL_COLOR_BUFFER_BIT);

    // working with the GL_MODELVIEW Matrix
    glMatrixMode(GL_MODELVIEW);

    //**********************************
    // we work on a copy of the current MODELVIEW matrix, hence we need to...
    //**********************************
    glPushMatrix();

    //**********************************
    // Rotate the robot around the x-axis and y-axis according to the relevant angles
    //**********************************

     glRotatef(robotAngleX, 1.0f, 0.0f, 0.0f);
     glRotatef(robotAngleY, 0.0f, 1.0f, 0.0f);

    // draw the robot
    drawRobot();

    //**********************************
    // "Release" the copy of the current MODELVIEW matrix
    //**********************************
    glPopMatrix();

    // flush drawing routines to the window
    glutSwapBuffers();
}


/**
 * Function that handles the special keys callback
 * @param[in] key the key that has been pressed
 * @param[in] x the mouse in window relative x-coordinate when the key was pressed
 * @param[in] y the mouse in window relative y-coordinate when the key was pressed
 */
void arrows(int key, int, int)
{
    //**********************************
    // Manage the update of RobotAngleX and RobotAngleY with the arrow keys
    //**********************************
    switch(key)
    {
        case GLUT_KEY_UP:
            robotAngleX = robotAngleX - 5.0f;
            break;

        case GLUT_KEY_DOWN:
            robotAngleX = robotAngleX + 5.0f;
            break;

        case GLUT_KEY_LEFT:
            robotAngleY = robotAngleY - 5.0f;
            break;

        case GLUT_KEY_RIGHT:
            robotAngleY = robotAngleY + 5.0f;
            break;

        default:
            break;
    }


    glutPostRedisplay();
}


/**
 * Function that handles the keyboard callback
 * @param key  the key that has been pressed
 * @param[in] x the mouse in window relative x-coordinate when the key was pressed
 * @param[in] y the mouse in window relative y-coordinate when the key was pressed
 */
void keyboard(unsigned char key, int, int)
{
    switch (key) {
        case 27:
            exit(0);
            break;
        //**********************************
        // Manage the update of Angle1 with the key 'a' and 'z'
        //**********************************
        case 'a' : bras2AngleX = bras2AngleX + 5.0f; break;
        case 'z' : bras2AngleX = bras2AngleX - 5.0f; break;
        case 'e' : bras3AngleX = bras3AngleX + 5.0f; break;
        case 'r' : bras3AngleX = bras3AngleX - 5.0f;  break;
        case 'o' : pincerOffset = std::min(pincerOffset + pincer_step, pincer_max); break;
        case 'l' : pincerOffset = std::max(pincerOffset - pincer_step, 0.0f); break;

        default:
            break;
    }

    glutPostRedisplay();
}


void init()
{
    glClearColor(0.f, 0.f, 0.f, 0.f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(65.0, 1.0, 1.0, 100.0);

    glShadeModel(GL_FLAT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // Place the camera
    gluLookAt(-1., 5., -1., .0, .0, 2., .0, 1., .0);
}


/**
 * Function called every time the main window is resized
 * @param[in] width the new window width in pixels
 * @param[in] height the new window height in pixels
 */
void reshape(int width, int height)
{

    // define the viewport transformation;
    glViewport(0, 0, width, height);
    if (width < height)
        glViewport(0, (height - width) / 2, width, width);
    else
        glViewport((width - height) / 2, 0, height, height);
}


/**
 * Function that prints out how to use the keyboard
 */
void usage()
{
    std::cout << "\n*******\n";
    std::cout << "Arrows key: rotate the whole robot\n";
    std::cout << "[a][z] : move the second joint of the arm\n";
    std::cout << "[e][r] : move the third joint of the arm\n";
    std::cout << "[o][l] : open/close the pincers\n";
    std::cout << "[esc]  : terminate\n";
    std::cout << "*******\n";
}


int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow(argv[0]);
    init();
    glutDisplayFunc(display);

    glutReshapeFunc(reshape);
    //**********************************
    // Register the keyboard function
    //**********************************
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(arrows);

    //**********************************
    // Register the special key function
    //**********************************


    // just print the help
    usage();

    glutMainLoop();

    return EXIT_SUCCESS;
}


