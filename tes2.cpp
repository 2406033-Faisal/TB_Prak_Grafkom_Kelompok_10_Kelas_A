#include <GL/glut.h>
#include <cmath>


float cameraAngleX = 20.0f;
float cameraAngleY = -45.0f;
float cameraDistance = 10.0f; 

void drawCube(float width, float height, float depth) {
    glPushMatrix();
    glScalef(width, height, depth);
    glutSolidCube(1.0f);
    glPopMatrix();
}

void drawCylinder(float radius, float height, int slices, int stacks) {
    glPushMatrix();
    GLUquadric* quadric = gluNewQuadric();
    gluCylinder(quadric, radius, radius, height, slices, stacks);
    gluDisk(quadric, 0.0, radius, slices, stacks); // Tutup bawah
    glTranslatef(0.0f, 0.0f, height);
    gluDisk(quadric, 0.0, radius, slices, stacks); // Tutup atas
    gluDeleteQuadric(quadric);
    glPopMatrix();
}

void drawGerobak() {
    glPushMatrix();
    glTranslatef(0.0f, 0.75f, 0.0f); 

    // Badan Gerobak (Coklat Tua)
    glColor3f(0.5f, 0.35f, 0.05f); 
    drawCube(2.0f, 1.0f, 1.0f);

    // Tiang Penopang Atap (Coklat Sedang)
    glColor3f(0.6f, 0.4f, 0.1f);
    glPushMatrix();
    glTranslatef(0.9f, 0.5f, 0.4f);
    drawCube(0.05f, 1.0f, 0.05f);
    glTranslatef(-1.8f, 0.0f, 0.0f);
    drawCube(0.05f, 1.0f, 0.05f);
    glTranslatef(0.0f, 0.0f, -0.8f);
    drawCube(0.05f, 1.0f, 0.05f);
    glTranslatef(1.8f, 0.0f, 0.0f);
    drawCube(0.05f, 1.0f, 0.05f);
    glPopMatrix();

    // Atap Gerobak (Biru)
    glColor3f(0.2f, 0.4f, 0.8f); 
    glPushMatrix();
    glTranslatef(0.0f, 1.0f, 0.0f);
    drawCube(2.2f, 0.1f, 1.2f); 
    glPopMatrix();

    // Roda (Hitam)
    glColor3f(0.1f, 0.1f, 0.1f);
    glPushMatrix();
    glTranslatef(-0.7f, -0.45f, 0.45f); 
    glRotatef(360.0f, 0.0f, 1.0f, 0.0f); 
    drawCylinder(0.3f, 0.1f, 16, 1);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-0.7f, -0.45f, -0.55f); 
    glRotatef(360.0f, 0.0f, 1.0f, 0.0f);
    drawCylinder(0.3f, 0.1f, 16, 1);
    glPopMatrix();

    // Gagang Gerobak (Coklat)
    glColor3f(0.5f, 0.35f, 0.05f);
    glPushMatrix();
    glTranslatef(1.1f, 0.4f, -0.4f); // gagang kanan
    drawCube(0.2f, 0.05f, 0.05f);
    glPopMatrix();
    
    glPushMatrix();
    glTranslatef(1.1f, 0.4f, 0.4f); // gagang kiri
    drawCube(0.2f, 0.05f, 0.05f);
    glPopMatrix();
    
    glPushMatrix();
    glTranslatef(0.95f, -0.6f, 0.0f); //penyangga depan
    glRotatef(90.0f, 0.0f, 0.0f, 90.0f);
    drawCube(0.2f, 0.05f, 0.05f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-0.5f, 0.3f, 0.2f);
    glColor3f(0.8f, 0.6f, 0.2f); // Gorengan
    drawCube(0.3f, 0.1f, 0.1f);
    glTranslatef(0.4f, 0.0f, 0.0f);
    glColor3f(0.9f, 0.3f, 0.1f); // Sate
    drawCube(0.2f, 0.1f, 0.1f);
    glPopMatrix();

    glPopMatrix();
}

void initLighting() {
    glEnable(GL_LIGHTING); 
    GLfloat global_ambient[] = { 0.5f, 0.5f, 0.5f, 1.0f };
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, global_ambient);
    glEnable(GL_COLOR_MATERIAL); 
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // --- Mengatur Kamera (Orbiting) ---
    glTranslatef(0.0f, 0.0f, -cameraDistance);
    glRotatef(cameraAngleX, 1.0f, 0.0f, 0.0f);
    glRotatef(cameraAngleY, 0.0f, 1.0f, 0.0f);

    glEnable(GL_DEPTH_TEST); 

    glColor3f(0.4f, 0.4f, 0.4f); 
    glPushMatrix();
    glTranslatef(0.0f, -0.05f, 0.0f);
    drawCube(10.0f, 0.1f, 10.0f);
    glPopMatrix();

    glPushMatrix();
    drawGerobak();
    glPopMatrix();

    glutSwapBuffers();
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0f, (float)w / (float)h, 0.1f, 100.0f);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

int lastMouseX, lastMouseY;
int mouseButton;

void mouse(int button, int state, int x, int y) {
    if (state == GLUT_DOWN) {
        lastMouseX = x;
        lastMouseY = y;
        mouseButton = button;
    }
}

void motion(int x, int y) {
    if (mouseButton == GLUT_LEFT_BUTTON) { 
        cameraAngleY += (x - lastMouseX) * 0.5f;
        cameraAngleX += (y - lastMouseY) * 0.5f;
    } else if (mouseButton == GLUT_RIGHT_BUTTON) { 
        cameraDistance -= (y - lastMouseY) * 0.1f;
        if (cameraDistance < 1.0f) cameraDistance = 1.0f;
    }
    lastMouseX = x;
    lastMouseY = y;
    glutPostRedisplay(); 
}

void keyboard(unsigned char key, int x, int y) {
    if (key == 'r' || key == 'R') { 
        cameraAngleX = 20.0f;
        cameraAngleY = -45.0f;
        cameraDistance = 10.0f;
        glutPostRedisplay();
    }
}

void initGL() {
    glClearColor(0.7f, 0.8f, 1.0f, 1.0f); 
    glShadeModel(GL_SMOOTH); 
    glEnable(GL_NORMALIZE);  
    initLighting(); 
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Gerobak");

    initGL();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMouseFunc(mouse);
    glutMotionFunc(motion);
    glutKeyboardFunc(keyboard);

    glutMainLoop();
    return 0;
}
