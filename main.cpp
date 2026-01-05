#include <GL/freeglut.h>
#include <cmath>
#include <iostream>

const float PI = 3.14159265f;
const float MOVE_SPEED = 0.08f;           // kecepatan gerak (WASD)
const float MOUSE_SENSITIVITY = 0.15f;    // sensitivitas mouse

// Kamera
float cameraPosX = 0.0f, cameraPosY = 3.0f, cameraPosZ = 8.0f;
float cameraYaw = 0.0f, cameraPitch = 0.0f;

// Mouse
bool mouseActive = false;
int lastMouseX = 0, lastMouseY = 0;

// Keyboard
bool keys[256] = {false};
bool ctrlPressed = false;

// Window
int windowWidth = 1200, windowHeight = 800;

// Pengaturan pencahayaan
bool lightingEnabled = true;
int lightMode = 1;              // 1=all, 2=ambient only, 3=diffuse only, 4=specular only
bool isDirectional = false;
bool isSpotlight = false;
float spotCutoff = 45.0f;
float spotExponent = 2.0f;
float linearAttenuation = 0.0f;
bool isShiny = true;

// =================================== INIT LIGHTING ===================================
void initLighting() {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);
    glShadeModel(GL_SMOOTH);

    GLfloat mat_specular[] = {1.0f, 1.0f, 1.0f, 1.0f};
    GLfloat mat_shininess[] = {50.0f};
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);
}

// =================================== UPDATE LIGHTING ===================================
void updateLightingLogic() {
    if (!lightingEnabled) {
        glDisable(GL_LIGHTING);
        return;
    }
    glEnable(GL_LIGHTING);

    GLfloat ambient[]  = {0.2f, 0.2f, 0.2f, 1.0f};
    GLfloat diffuse[]  = {0.8f, 0.8f, 0.8f, 1.0f};
    GLfloat specular[] = {1.0f, 1.0f, 1.0f, 1.0f};
    GLfloat black[]    = {0.0f, 0.0f, 0.0f, 1.0f};

    // Pilih komponen cahaya sesuai mode
    if (lightMode == 1) {      // semua nyala
        glLightfv(GL_LIGHT0, GL_AMBIENT,  ambient);
        glLightfv(GL_LIGHT0, GL_DIFFUSE,  diffuse);
        glLightfv(GL_LIGHT0, GL_SPECULAR, specular);
    } else if (lightMode == 2) { // ambient only
        glLightfv(GL_LIGHT0, GL_AMBIENT,  ambient);
        glLightfv(GL_LIGHT0, GL_DIFFUSE,  black);
        glLightfv(GL_LIGHT0, GL_SPECULAR, black);
    } else if (lightMode == 3) { // diffuse only
        glLightfv(GL_LIGHT0, GL_AMBIENT,  black);
        glLightfv(GL_LIGHT0, GL_DIFFUSE,  diffuse);
        glLightfv(GL_LIGHT0, GL_SPECULAR, black);
    } else if (lightMode == 4) { // specular only
        glLightfv(GL_LIGHT0, GL_AMBIENT,  black);
        glLightfv(GL_LIGHT0, GL_DIFFUSE,  black);
        glLightfv(GL_LIGHT0, GL_SPECULAR, specular);
    }

    // Posisi cahaya (w = 1.0 ? point light, w = 0.0 ? directional)
    GLfloat w = isDirectional ? 0.0f : 1.0f;
    GLfloat light_pos[] = {0.0f, 5.0f, 0.0f, w};
    glLightfv(GL_LIGHT0, GL_POSITION, light_pos);

    // Spotlight
    if (isSpotlight) {
        GLfloat spotDir[] = {0.0f, -1.0f, 0.0f};   // arah ke bawah
        glLightfv(GL_LIGHT0, GL_SPOT_DIRECTION, spotDir);
        glLightf(GL_LIGHT0, GL_SPOT_CUTOFF, spotCutoff);
        glLightf(GL_LIGHT0, GL_SPOT_EXPONENT, spotExponent);
    } else {
        glLightf(GL_LIGHT0, GL_SPOT_CUTOFF, 180.0f); // non-spotlight
    }

    // Attenuation
    glLightf(GL_LIGHT0, GL_CONSTANT_ATTENUATION,  1.0f);
    glLightf(GL_LIGHT0, GL_LINEAR_ATTENUATION,   linearAttenuation);
    glLightf(GL_LIGHT0, GL_QUADRATIC_ATTENUATION,0.0f);

    // Shininess (specular highlight)
    GLfloat mat_spec[] = isShiny ? 
        std::array{1.0f,1.0f,1.0f,1.0f} : std::array{0.0f,0.0f,0.0f,1.0f};
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_spec);
}

// =================================== OBJEK ===================================
void drawTeapot() {
    glColor3f(0.70f, 0.30f, 0.05f);
    glPushMatrix();
    glTranslatef(0.0f, 0.8f, 0.0f);
    glutSolidTeapot(0.5);
    glPopMatrix();
}

void drawLightSource() {
    if (!lightingEnabled) return;

    glDisable(GL_LIGHTING);
    glPushMatrix();
    glTranslatef(0.0f, 5.0f, 0.0f);

    if (isDirectional) glColor3f(1.0f, 1.0f, 0.0f);     // kuning = directional
    else               glColor3f(1.0f, 1.0f, 1.0f);     // putih = point/spot

    if (isSpotlight) glutWireSphere(0.2, 12, 12);
    else             glutSolidSphere(0.15, 20, 20);

    glPopMatrix();
    glEnable(GL_LIGHTING);
}

void drawFloor() {
    // Lantai utama
    glBegin(GL_QUADS);
    glColor3f(0.2f, 0.2f, 0.25f);
    glVertex3f(-10.0f, 0.0f, -10.0f);
    glVertex3f(-10.0f, 0.0f,  10.0f);
    glVertex3f( 10.0f, 0.0f,  10.0f);
    glVertex3f( 10.0f, 0.0f, -10.0f);
    glEnd();

    // Grid
    glDisable(GL_LIGHTING);
    glColor3f(0.35f, 0.35f, 0.4f);
    glBegin(GL_LINES);
    for (float i = -10.0f; i <= 10.0f; i += 1.0f) {
        glVertex3f(i, 0.01f, -10.0f); glVertex3f(i, 0.01f, 10.0f);
        glVertex3f(-10.0f, 0.01f, i); glVertex3f(10.0f, 0.01f, i);
    }
    glEnd();
    if (lightingEnabled) glEnable(GL_LIGHTING);
}

// =================================== KAMERA ===================================
void updateCamera() {
    float yawRad   = cameraYaw   * PI / 180.0f;
    float pitchRad = cameraPitch * PI / 180.0f;

    float forwardX =  sin(yawRad) * cos(pitchRad);
    float forwardY = -sin(pitchRad);
    float forwardZ = -cos(yawRad) * cos(pitchRad);

    float rightX = sin(yawRad + PI/2.0f);
    float rightZ = -cos(yawRad + PI/2.0f);

    if (keys['w'] || keys['W']) {
        cameraPosX += forwardX * MOVE_SPEED;
        cameraPosY += forwardY * MOVE_SPEED;
        cameraPosZ += forwardZ * MOVE_SPEED;
    }
    if (keys['s'] || keys['S']) {
        cameraPosX -= forwardX * MOVE_SPEED;
        cameraPosY -= forwardY * MOVE_SPEED;
        cameraPosZ -= forwardZ * MOVE_SPEED;
    }
    if (keys['a'] || keys['A']) {
        cameraPosX -= rightX * MOVE_SPEED;
        cameraPosZ -= rightZ * MOVE_SPEED;
    }
    if (keys['d'] || keys['D']) {
        cameraPosX += rightX * MOVE_SPEED;
        cameraPosZ += rightZ * MOVE_SPEED;
    }
    if (keys[' ']) cameraPosY += MOVE_SPEED;           // spasi = naik
    if (ctrlPressed) cameraPosY -= MOVE_SPEED;         // Ctrl = turun
}

// =================================== DISPLAY ===================================
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, (double)windowWidth/windowHeight, 0.1, 100.0);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    float yawRad   = cameraYaw   * PI / 180.0f;
    float pitchRad = cameraPitch * PI / 180.0f;

    float lookX = cameraPosX + sin(yawRad) * cos(pitchRad);
    float lookY = cameraPosY - sin(pitchRad);
    float lookZ = cameraPosZ - cos(yawRad) * cos(pitchRad);

    gluLookAt(cameraPosX, cameraPosY, cameraPosZ,
              lookX, lookY, lookZ,
              0.0f, 1.0f, 0.0f);

    updateLightingLogic();

    drawFloor();
    drawTeapot();
    drawLightSource();

    glutSwapBuffers();
}

// =================================== INPUT ===================================
void keyboard(unsigned char key, int x, int y) {
    keys[key] = true;

    if (key == 27) exit(0);                     // ESC = keluar
    if (key == 'l' || key == 'L') lightingEnabled = !lightingEnabled;

    if (key >= '1' && key <= '4') lightMode = key - '0';

    if (key == 'y' || key == 'Y') isDirectional = !isDirectional;
    if (key == 'h' || key == 'H') isSpotlight   = !isSpotlight;

    if (key == 'j' || key == 'J') { spotCutoff -= 2.0f; if (spotCutoff < 0.0f) spotCutoff = 0.0f; }
    if (key == 'k' || key == 'K') { spotCutoff += 2.0f; if (spotCutoff > 90.0f) spotCutoff = 90.0f; }

    if (key == 'n' || key == 'N') linearAttenuation += 0.05f;
    if (key == 'm' || key == 'M') { linearAttenuation -= 0.05f; if (linearAttenuation < 0) linearAttenuation = 0; }

    if (key == 'i' || key == 'I') isShiny = !isShiny;
}

void keyboardUp(unsigned char key, int x, int y) {
    keys[key] = false;
}

void special(int key, int x, int y) {
    if (key == GLUT_KEY_CTRL_L || key == GLUT_KEY_CTRL_R) ctrlPressed = true;
}

void specialUp(int key, int x, int y) {
    if (key == GLUT_KEY_CTRL_L || key == GLUT_KEY_CTRL_R) ctrlPressed = false;
}

void mouseMotion(int x, int y) {
    if (!mouseActive) return;

    int cx = windowWidth  / 2;
    int cy = windowHeight / 2;

    float deltaX = (x - cx) * MOUSE_SENSITIVITY;
    float deltaY = (y - cy) * MOUSE_SENSITIVITY;

    cameraYaw   += deltaX;
    cameraPitch += deltaY;

    if (cameraPitch >  89.0f) cameraPitch =  89.0f;
    if (cameraPitch < -89.0f) cameraPitch = -89.0f;

    glutWarpPointer(cx, cy);
}

void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        mouseActive = true;
        glutSetCursor(GLUT_CURSOR_NONE);
        glutWarpPointer(windowWidth/2, windowHeight/2);
    }
}

void idle() {
    updateCamera();
    glutPostRedisplay();
}

void reshape(int w, int h) {
    windowWidth = w;
    windowHeight = h;
    glViewport(0, 0, w, h);
}

// =================================== MAIN ===================================
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(windowWidth, windowHeight);
    glutCreateWindow("MODUL 11 - Pencahayaan Lanjutan");
    glutFullScreen();                     // optional, hapus jika tidak mau fullscreen

    glClearColor(0.1f, 0.1f, 0.15f, 1.0f);
    initLighting();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutKeyboardUpFunc(keyboardUp);
    glutSpecialFunc(special);
    glutSpecialUpFunc(specialUp);
    glutMotionFunc(mouseMotion);
    glutPassiveMotionFunc(mouseMotion);
    glutMouseFunc(mouse);
    glutIdleFunc(idle);

    glutMainLoop();
    return 0;
}
