#include <GL/glut.h>
#include <cmath>
#include <iostream>

bool isWalking = false;
float legAngle = 0.0f; // Angle for the walking animation
bool isRunning = false;
float runAngle = 0.0f; // Angle for the running animation

float leftArmRotation = 0.0f;
float rightArmRotation = 0.0f;

float leftLegRotation = 0.0f; // Add this line for left leg rotation
float rightLegRotation = 0.0f; // Add this line for right leg rotation

// Additional angles for limb joints
float elbowAngle = 0.0f;
float kneeAngle = 0.0f;

bool light0Enabled = false; // State of light 0
bool light1Enabled = false; // State of light 1

void setupLights() {
    GLfloat light0_ambient[] = { 0.2f, 0.2f, 0.2f, 1.0f };
    GLfloat light0_diffuse[] = { 0.8f, 0.8f, 0.8f, 1.0f };
    GLfloat light0_specular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    GLfloat light0_position[] = { 1.0f, 1.0f, 1.0f, 0.0f };

    GLfloat light1_ambient[] = { 0.2f, 0.2f, 0.2f, 1.0f };
    GLfloat light1_diffuse[] = { 0.5f, 0.5f, 0.5, 1.0f };
    GLfloat light1_specular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    GLfloat light1_position[] = { -1.0f, -1.0f, 1.0f, 0.0f };

    glLightfv(GL_LIGHT0, GL_AMBIENT, light0_ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light0_diffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, light0_specular);
    glLightfv(GL_LIGHT0, GL_POSITION, light0_position);

    glLightfv(GL_LIGHT1, GL_AMBIENT, light1_ambient);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, light1_diffuse);
    glLightfv(GL_LIGHT1, GL_SPECULAR, light1_specular);
    glLightfv(GL_LIGHT1, GL_POSITION, light1_position);
}

void toggleLights() {
    if (light0Enabled) {
        glEnable(GL_LIGHT0);
    } else {
        glDisable(GL_LIGHT0);
    }

    if (light1Enabled) {
        glEnable(GL_LIGHT1);
    } else {
        glDisable(GL_LIGHT1);
    }
}

// Robot class definition
class Robot {
public:
    // Constructor
    Robot() {
        // Initialize robot model with two degrees of freedom
    }

    // Render the robot
    void draw() {
        // Draw head
        glPushMatrix();
        glColor3f(0.0, 0.0, 1.0); // Blue color
        glTranslatef(0.0, 1.75, 0.0); // Translate to where the head should be
        glutSolidCube(0.5); // Head is a 0.5x0.5x0.5 cube

        // Draw eyes
        glColor3f(1.0, 1.0, 1.0); // White color for eyes
        glTranslatef(-0.15, 0.1, 0.25); // Position for left eye
        glutSolidSphere(0.05, 10, 10); // Small sphere for left eye
        glTranslatef(0.3, 0.0, 0.0); // Position for right eye
        glutSolidSphere(0.05, 10, 10); // Small sphere for right eye

        // Draw nose
        glColor3f(1.0, 0.5, 0.5); // Nose color
        glTranslatef(-0.15, -0.1, 0.0); // Position for nose
        glutSolidCone(0.05, 0.2, 10, 10); // Small cone for nose

        // Draw mouth
        glColor3f(1.0, 0.0, 0.0); // Red color for mouth
        glTranslatef(0.0, -0.1, 0.05); // Position for mouth
        glScalef(7, 0.3, 0.4); // Scale to make an elongated shape for mouth
        glutSolidCube(0.1); // Small cube for mouth
        glPopMatrix();

        // Draw body
        glPushMatrix();
        glColor3f(0.0, 0.0, 1.0); // Blue color
        glTranslatef(0.0, 1.0, 0.0); // Center of the robot
        glScalef(1.0, 2.0, 0.5); // Scale cube into rectangular prism
        glutSolidCube(1.0); // Body
        glPopMatrix();

        // Draw arms
        drawArm(-0.75, 1.0, 0.0, leftArmRotation, elbowAngle); // Left arm
        drawArm(0.75, 1.0, 0.0, rightArmRotation, -elbowAngle); // Right arm

        // Draw legs
        drawLeg(-0.35, 0.0, 0.0, leftLegRotation, kneeAngle); // Left leg
        drawLeg(0.35, 0.0, 0.0, rightLegRotation, -kneeAngle); // Right leg
    }

private:
    void drawArm(float x, float y, float z, float shoulderAngle, float elbowAngle) {
        // Draw upper arm
        glPushMatrix();
        glColor3f(0.0, 0.0, 1.0); // Blue color
        glTranslatef(x, y, z); // Position to the side of the body
        glRotatef(shoulderAngle, 1, 0, 0); // Rotate for shoulder joint
        glScalef(0.2, 2, 0.2); // Scale to make it like an upper arm
        glutSolidCube(1.0);
        // Translate and rotate for the elbow joint
        glTranslatef(0.0, -0.5, 0.0); // Position for lower arm
        glRotatef(elbowAngle, 1, 0, 0); // Rotate for elbow joint
        glutSolidCube(0.5); // Draw lower arm
        glPopMatrix();
    }

    void drawLeg(float x, float y, float z, float hipAngle, float kneeAngle) {
        // Draw upper leg
        glPushMatrix();
        glColor3f(0.0, 0.0, 1.0); // Blue color
        glTranslatef(x, y, z); // Position to the side of the body
        glRotatef(hipAngle, 1, 0, 0); // Rotate for hip joint
        glScalef(0.3, 1, 0.3); // Scale to make it like an upper leg
        glutSolidCube(1.0);
        // Translate and rotate for the knee joint
        glTranslatef(0.0, -0.5, 0.0); // Position for lower leg
        glRotatef(kneeAngle, 10, 0, 0); // Rotate for knee joint
        glutSolidCube(0.5); // Draw lower leg
        glPopMatrix();
    }
};

void updateAnimation() {
    if (isWalking || isRunning) {
        float speed = isRunning ? 0.03f : 0.003f; // Faster speed for running
        legAngle += speed;
        if (legAngle > 2 * M_PI) {
            legAngle -= 2 * M_PI;
        }

        // Update arm and leg rotations
        leftLegRotation = sin(legAngle) * (isRunning ? 30.0f : 20.0f);
        rightLegRotation = sin(legAngle + M_PI) * (isRunning ? 30.0f : 20.0f);
        leftArmRotation = -leftLegRotation; // Arms swing in opposite phase
        rightArmRotation = -rightLegRotation;
    } else {
        // Reset angles if not walking or running
        leftLegRotation = rightLegRotation = leftArmRotation = rightArmRotation = 0.0f;
    }
}

// Camera control variables
float theta = M_PI / 4, phi = M_PI / 6, radius = 5.0f;
int lastX, lastY;
int mouseButtonPressed = 0; // No mouse button pressed

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, (GLfloat)w / (GLfloat)h, 0.1, 100.0);
    glMatrixMode(GL_MODELVIEW);
}


// Robot instance
Robot robot;

// Function to update camera position
void updateCamera() {
    float x = radius * sinf(phi) * cosf(theta);
    float y = radius * cosf(phi);
    float z = radius * sinf(phi) * sinf(theta);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(x, y, z, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);
}

// GLUT display callback function
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // Update camera
    updateCamera();

    // Toggle lights before drawing the robot
    toggleLights();

    // Draw the robot
    robot.draw();

    glutSwapBuffers();
}

// GLUT idle callback function
void idle() {
    updateAnimation(); // Update the animation for walking or running
    glutPostRedisplay();
}

// Function to handle keyboard inputs
void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case 27: // ESC key
            exit(0);
            break;
    }
}


// Function to handle menu actions
void menu(int item) {
    switch (item) {
        case 0:
            light0Enabled = true;
            break;
        case 1:
            light0Enabled = false;
            break;
        case 2:
            light1Enabled = true;
            break;
        case 3:
            light1Enabled = false;
            break;
        case 4: // STOP
            isWalking = false;
            isRunning = false;
            break;
        case 5: // WALK
            isWalking = true;
            isRunning = false; // Stop running if we start walking
            break;
        case 6: // RUN
            isRunning = true;
            isWalking = false; // Stop walking if we start running
            break;
        case 7: // EXIT
            exit(0);
            break;
    }
    toggleLights(); // Update the lights based on the new state
    glutPostRedisplay();
}



// Function to create the pop-up menu
void createMenu() {
    int light0Menu = glutCreateMenu(menu);
    glutAddMenuEntry("On", 0);
    glutAddMenuEntry("Off", 1);

    int light1Menu = glutCreateMenu(menu);
    glutAddMenuEntry("On", 2);
    glutAddMenuEntry("Off", 3);

    int lightingMenu = glutCreateMenu(menu);
    glutAddSubMenu("Light 0", light0Menu);
    glutAddSubMenu("Light 1", light1Menu);

    int actionsMenu = glutCreateMenu(menu);
    glutAddMenuEntry("STOP", 4);
    glutAddMenuEntry("WALK", 5);
    glutAddMenuEntry("RUN", 6);

    int mainMenu = glutCreateMenu(menu);
    glutAddSubMenu("LIGHTING CONTROL", lightingMenu);
    glutAddSubMenu("ROBOT ACTIONS", actionsMenu);
    glutAddMenuEntry("EXIT", 7);

    glutAttachMenu(GLUT_RIGHT_BUTTON);
}

// Function to handle mouse button press events
void mouse(int button, int state, int x, int y) {
    lastX = x;
    lastY = y;

    if (state == GLUT_DOWN) {
        if (button == GLUT_LEFT_BUTTON) {
            mouseButtonPressed |= 1; // Set left button bit
        } else if (button == GLUT_RIGHT_BUTTON) {
            mouseButtonPressed |= 2; // Set right button bit
            createMenu(); // Call the function to create the menu
        }
    } else if (state == GLUT_UP) {
        if (button == GLUT_LEFT_BUTTON) {
            mouseButtonPressed &= ~1; // Clear left button bit
        } else if (button == GLUT_RIGHT_BUTTON) {
            mouseButtonPressed &= ~2; // Clear right button bit
        }
    }
}

// Function to handle mouse motion events
void motion(int x, int y) {
    int dx = x - lastX;
    int dy = y - lastY;
    lastX = x;
    lastY = y;

    // Rotate camera
    if (mouseButtonPressed == 1) { // Only left button pressed
        theta -= dx * 0.01f;
        phi += dy * 0.01f;

        // Clamp phi to avoid singularity at the poles
        phi = std::min(std::max(0.1f, phi), (float)(M_PI - 0.1));
    }
    // Zoom camera
    else if (mouseButtonPressed == 3) { // Both left and right buttons pressed
        radius += dy * 0.1f;
        radius = std::max(0.1f, radius); // Avoid negative radius
    }

    updateCamera();
    glutPostRedisplay();
}


// Main function
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(640, 480);
    glutCreateWindow("3D Humanoid Robot");

    // Register callback functions
    glEnable(GL_LIGHTING); // Enable lighting
    setupLights(); // Setup lights with their initial parameters
    toggleLights(); // Initially disable lights until toggled on
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_NORMALIZE); // Automatically normalize normals
    glutReshapeFunc(reshape);
    glutDisplayFunc(display);
    glutIdleFunc(idle);
    glutKeyboardFunc(keyboard);
    glutMouseFunc(mouse);
    glutMotionFunc(motion); // Register the motion callback
    

    glEnable(GL_DEPTH_TEST);

    // Set up initial OpenGL environment
    glClearColor(0.1f, 0.1f, 0.1f, 1.0f); // Set background color

    createMenu(); // Create the menu when the program starts

    glutMainLoop(); // Enter GLUT main loop

    return 0;
}
