#include <stdlib.h>
#include <stdio.h>

// Nếu bạn cài GLUT thường thì dùng <GL/glut.h>
// Nếu dùng FreeGLUT (khuyên dùng) thì:
#include <GL/freeglut.h>

typedef GLfloat Vec3[3];

// Mức chia nhỏ (subdivision level)
int gLevel = 0;

// Vẽ một tam giác
void drawTriangle(const Vec3 A, const Vec3 B, const Vec3 C)
{
    glBegin(GL_TRIANGLES);
        glVertex3fv(A);
        glVertex3fv(B);
        glVertex3fv(C);
    glEnd();
}

// Vẽ tứ diện với 4 mặt có màu khác nhau
void drawTetra(const Vec3 V1, const Vec3 V2, const Vec3 V3, const Vec3 V4)
{
    // Mặt 1: trắng
    glColor3f(1.0f, 1.0f, 1.0f);
    drawTriangle(V1, V2, V3);

    // Mặt 2: đỏ
    glColor3f(1.0f, 0.0f, 0.0f);
    drawTriangle(V1, V3, V4);

    // Mặt 3: xanh lá
    glColor3f(0.0f, 1.0f, 0.0f);
    drawTriangle(V1, V2, V4);

    // Mặt 4: xanh dương
    glColor3f(0.0f, 0.0f, 1.0f);
    drawTriangle(V2, V3, V4);
}

// Chia nhỏ tứ diện đệ quy
void subdivideTetra(const Vec3 V1,
                    const Vec3 V2,
                    const Vec3 V3,
                    const Vec3 V4,
                    int level)
{
    if (level > 0)
    {
        Vec3 V12, V23, V31, V14, V24, V34;

        for (int i = 0; i < 3; ++i)
        {
            V12[i] = (V1[i] + V2[i]) * 0.5f;
            V23[i] = (V2[i] + V3[i]) * 0.5f;
            V31[i] = (V3[i] + V1[i]) * 0.5f;

            V14[i] = (V1[i] + V4[i]) * 0.5f;
            V24[i] = (V2[i] + V4[i]) * 0.5f;
            V34[i] = (V3[i] + V4[i]) * 0.5f;
        }

        subdivideTetra(V1,  V12, V31, V14, level - 1);
        subdivideTetra(V12, V2,  V23, V24, level - 1);
        subdivideTetra(V31, V23, V3,  V34, level - 1);
        subdivideTetra(V14, V24, V34, V4,  level - 1);
    }
    else
    {
        drawTetra(V1, V2, V3, V4);
    }
}

// Hàm vẽ chính
void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // 4 đỉnh của tứ diện
    Vec3 P[4] = {
        {-0.5f, -0.5f,  0.0f},
        { 0.5f, -0.5f,  0.0f},
        { 0.0f,  0.5f,  0.0f},
        { 0.0f,  0.0f,  0.8f}
    };

    glLoadIdentity();
    gluLookAt(0.0, 0.0, 3.0,   // eye
              0.0, 0.0, 0.0,   // center
              0.0, 1.0, 0.0);  // up

    subdivideTetra(P[0], P[1], P[2], P[3], gLevel);

    glutSwapBuffers();
}

// Thay đổi kích thước cửa sổ
void reshape(int w, int h)
{
    if (h == 0) h = 1;

    glViewport(0, 0, w, h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, (GLfloat)w / (GLfloat)h, 0.1, 10.0);

    glMatrixMode(GL_MODELVIEW);
}

// Menu callback
void menuCallback(int value)
{
    if (value >= 0 && value <= 3)
    {
        gLevel = value;
        printf("Subdivision level = %d\n", gLevel);
        glutPostRedisplay();
    }
    else if (value == 99)
    {
        exit(0);
    }
}

// Tạo menu chuột phải
void createPopupMenu(void)
{
    int subMenuId = glutCreateMenu(menuCallback);
    glutAddMenuEntry("Level 0", 0);
    glutAddMenuEntry("Level 1", 1);
    glutAddMenuEntry("Level 2", 2);
    glutAddMenuEntry("Level 3", 3);

    int mainMenuId = glutCreateMenu(menuCallback);
    glutAddSubMenu("Subdivision Level", subMenuId);
    glutAddMenuEntry("Exit", 99);

    glutAttachMenu(GLUT_RIGHT_BUTTON);
}

// Bàn phím
void keyboard(unsigned char key, int x, int y)
{
    if (key == 'q' || key == 'Q' || key == 27) // 27 = ESC
    {
        exit(0);
    }
}

int main(int argc, char *argv[])
{
    gLevel = 0;

    glutInit(&argc, argv);
    glutInitWindowSize(600, 600);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);

    glutCreateWindow("S11259020 - Tetra Subdivision (Windows)");

    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glEnable(GL_DEPTH_TEST);

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);

    createPopupMenu();

    glutMainLoop();
    return 0;
}