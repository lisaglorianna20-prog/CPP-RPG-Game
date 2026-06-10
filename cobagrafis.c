#include <GL/glut.h>
#include <cmath>
#include <algorithm>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Status Global
bool isWalking = false, isRunning = false, isClasped = false;
bool revEnabled = true, rotEnabled = true;
bool l0 = true, l1 = true;

// Variabel Kamera Sesuai Figure 3 (Spherical Coordinates)
float r = 10.0f;
float theta = 0.0f; 
float phi = 1.57f; // Sekitar 90 derajat dalam radian
float legAngle = 0.0f, satRev = 0.0f, satRot = 0.0f, claspProg = 0.0f;
int lastX, lastY, mouseState = 0;

void init() {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_COLOR_MATERIAL);
    glClearColor(0.1, 0.1, 0.1, 1.0);
}

void setupLights() {
    GLfloat p0[] = { 5.0, 5.0, 5.0, 1.0 };
    GLfloat p1[] = { -5.0, -5.0, 5.0, 1.0 };
    GLfloat white[] = { 1.0, 1.0, 1.0, 1.0 };
    GLfloat blue[] = { 0.4, 0.4, 0.8, 1.0 };

    if (l0) glEnable(GL_LIGHT0); else glDisable(GL_LIGHT0);
    glLightfv(GL_LIGHT0, GL_POSITION, p0);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, white);

    if (l1) glEnable(GL_LIGHT1); else glDisable(GL_LIGHT1);
    glLightfv(GL_LIGHT1, GL_POSITION, p1);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, blue);
}

// Lengan 2-DOF (Shoulder & Elbow)
void drawArm(float x, float y, float swing, bool left) {
    glPushMatrix();
    glTranslatef(x, y, 0);
    
    // Animasi transisi Clap (Bahu)
    float shX = (1.0f - claspProg) * swing + (claspProg * -40.0f);
    float shY = claspProg * (left ? 45.0f : -45.0f);
    glRotatef(shX, 1, 0, 0);
    glRotatef(shY, 0, 1, 0);

    glColor3f(0.2, 0.6, 1.0);
    glPushMatrix(); glScalef(0.2, 0.6, 0.2); glTranslatef(0, -0.5, 0); glutSolidCube(1.0); glPopMatrix();

    // Siku (Elbow) - Sendi ke-2
    glTranslatef(0, -0.6, 0);
    float elX = (1.0f - claspProg) * -10.0f + (claspProg * -90.0f);
    glRotatef(elX, 1, 0, 0);
    glPushMatrix(); glScalef(0.18, 0.6, 0.18); glTranslatef(0, -0.5, 0); glutSolidCube(1.0); glPopMatrix();
    glPopMatrix();
}

// Kaki 2-DOF (Hip & Knee)
void drawLeg(float x, float y, float swing) {
    glPushMatrix();
    glTranslatef(x, y, 0);
    glRotatef(swing, 1, 0, 0); // Pinggul
    
    glColor3f(0.2, 0.6, 1.0);
    glPushMatrix(); glScalef(0.35, 0.7, 0.35); glTranslatef(0, -0.5, 0); glutSolidCube(1.0); glPopMatrix();

    // Lutut (Knee) - Sendi ke-2
    glTranslatef(0, -0.7, 0);
    float knee = (swing > 0) ? swing * 0.8f : 5.0f;
    glRotatef(knee, 1, 0, 0);
    glPushMatrix(); glScalef(0.3, 0.7, 0.3); glTranslatef(0, -0.5, 0); glutSolidCube(1.0); glPopMatrix();
    glPopMatrix();
}

void drawRobot() {
    // Body & Face
    glPushMatrix(); glScalef(1.1, 1.5, 0.6); glutSolidCube(1.0); glPopMatrix();
    glPushMatrix(); glTranslatef(0, 1.1, 0); glutSolidCube(0.5); // Head
    glColor3f(1,1,1); glPushMatrix(); glTranslatef(-0.15,0.1,0.25); glutSolidSphere(0.05,10,10); glPopMatrix();
    glPushMatrix(); glTranslatef(0.15,0.1,0.25); glutSolidSphere(0.05,10,10); glPopMatrix();
    glColor3f(0,0,0); glPushMatrix(); glTranslatef(0,-0.15,0.25); glScalef(2,0.5,1); glutSolidCube(0.05); glPopMatrix();
    glPopMatrix();

    float s = (isWalking || isRunning) ? sin(legAngle) * (isRunning ? 40 : 20) : 0;
    drawArm(-0.65, 0.6, -s, true); drawArm(0.65, 0.6, s, false);
    drawLeg(-0.3, -0.75, s); drawLeg(0.3, -0.75, -s);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // Rotasi Sesuai Figure 3 Polar Coordinates
    float camX = r * sin(phi) * cos(theta);
    float camY = r * cos(phi);
    float camZ = r * sin(phi) * sin(theta);

    gluLookAt(camX, camY, camZ, 0, 0, 0, 0, 1, 0);
    setupLights();

    // Satelit Revolusi & Rotasi
    glPushMatrix();
    if(revEnabled) satRev += 0.5f; glRotatef(satRev, 0, 1, 0);
    glTranslatef(3.5, 1.0, 0);
    if(rotEnabled) satRot += 2.0f; glRotatef(satRot, 1, 1, 1);
    glBegin(GL_TRIANGLES);
    glColor3f(1,0,0); glVertex3f(0,0.5,0); glVertex3f(-0.3,-0.3,0.3); glVertex3f(0.3,-0.3,0.3);
    glColor3f(0,1,0); glVertex3f(0,0.5,0); glVertex3f(0.3,-0.3,0.3); glVertex3f(0,-0.3,-0.3);
    glColor3f(0,0,1); glVertex3f(0,0.5,0); glVertex3f(0,-0.3,-0.3); glVertex3f(-0.3,-0.3,0.3);
    glEnd();
    glPopMatrix();

    drawRobot();
    glutSwapBuffers();
}

void reshape(int w, int h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (float)w / h, 1.0, 100.0);
    glMatrixMode(GL_MODELVIEW);
}

void idle() {
    if (isWalking) legAngle += 0.05f;
    if (isRunning) legAngle += 0.15f;
    if (isClasped) { if(claspProg < 1.0f) claspProg += 0.02f; }
    else { if(claspProg > 0.0f) claspProg -= 0.01f; }
    glutPostRedisplay();
}

void menu(int id) {
    if(id==1) l0=true; if(id==2) l0=false;
    if(id==3) l1=true; if(id==4) l1=false;
    if(id==5) {isWalking=isRunning=isClasped=false;}
    if(id==6) {isWalking=true; isRunning=isClasped=false;}
    if(id==7) {isRunning=true; isWalking=isClasped=false;}
    if(id==8) {isClasped=true; isWalking=isRunning=false;}
    if(id==9) revEnabled=true; if(id==10) revEnabled=false;
    if(id==11) rotEnabled=true; if(id==12) rotEnabled=false;
    if(id==13) exit(0);
}

void mouse(int button, int state, int x, int y) {
    lastX = x; lastY = y;
    if (state == GLUT_DOWN) {
        if (button == GLUT_LEFT_BUTTON) mouseState |= 1;
        if (button == GLUT_RIGHT_BUTTON) mouseState |= 2;
    } else {
        if (button == GLUT_LEFT_BUTTON) mouseState &= ~1;
        if (button == GLUT_RIGHT_BUTTON) mouseState &= ~2;
    }
}

void motion(int x, int y) {
    int dx = x - lastX, dy = y - lastY;
    if (mouseState == 1) { 
        theta += dx * 0.01f;
        phi -= dy * 0.01f;
        if (phi < 0.1f) phi = 0.1f;
        if (phi > M_PI - 0.1f) phi = M_PI - 0.1f;
    } else if (mouseState == 3) { 
        r += dy * 0.1f;
        if (r < 2.0f) r = 2.0f;
    }
    lastX = x; lastY = y;
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Animated Robot 2-DOF");
    init();

    int m0 = glutCreateMenu(menu); glutAddMenuEntry("On", 1); glutAddMenuEntry("Off", 2);
    int m1 = glutCreateMenu(menu); glutAddMenuEntry("On", 3); glutAddMenuEntry("Off", 4);
    int mL = glutCreateMenu(menu); glutAddSubMenu("LIGHT-0", m0); glutAddSubMenu("LIGHT-1", m1);
    int mA = glutCreateMenu(menu); glutAddMenuEntry("Stop", 5); glutAddMenuEntry("Walk", 6); glutAddMenuEntry("Run", 7); glutAddMenuEntry("Clasped-Hands", 8);
    int mRv = glutCreateMenu(menu); glutAddMenuEntry("On", 9); glutAddMenuEntry("Off", 10);
    int mRt = glutCreateMenu(menu); glutAddMenuEntry("On", 11); glutAddMenuEntry("Off", 12);
    int mS = glutCreateMenu(menu); glutAddSubMenu("Revolution", mRv); glutAddSubMenu("Rotation", mRt);

    glutCreateMenu(menu);
    glutAddSubMenu("LIGHTING CONTROL", mL); 
    glutAddSubMenu("ROBOT ACTIONS", mA); 
    glutAddSubMenu("SATELLITE CONTROL", mS); 
    glutAddMenuEntry("EXIT", 13);
    glutAttachMenu(GLUT_RIGHT_BUTTON);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape); // Memanggil fungsi normal, bukan lambda
    glutMouseFunc(mouse);
    glutMotionFunc(motion);
    glutIdleFunc(idle);
    glutMainLoop();
    return 0;
}
