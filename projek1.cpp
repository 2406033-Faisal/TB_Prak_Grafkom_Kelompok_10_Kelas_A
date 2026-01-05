#include <GL/glut.h>
#include <cmath> // Untuk sin dan cos dalam menggambar lingkaran/silinder

// --- Variabel Global untuk Kamera dan Animasi (Opsional) ---
float cameraAngleX = 20.0f;
float cameraAngleY = -45.0f;
float cameraDistance = 15.0f;

// --- Fungsi Pembantu: Menggambar Kubus ---
void drawCube(float width, float height, float depth) {
    glPushMatrix();
    glScalef(width, height, depth);
    glutSolidCube(1.0f);
    glPopMatrix();
}

// --- Fungsi Pembantu: Menggambar Silinder ---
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

// --- 1. Fungsi Menggambar Gerobak Angkringan ---
void drawGerobak() {
    glPushMatrix();
    glTranslatef(0.0f, 0.75f, 0.0f); // Posisikan gerobak agak naik dari lantai

    // Badan Gerobak (Coklat Tua)
    glColor3f(0.5f, 0.35f, 0.05f); // Kayu Gelap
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
    glColor3f(0.2f, 0.4f, 0.8f); // Biru Atap
    glPushMatrix();
    glTranslatef(0.0f, 1.0f, 0.0f);
    drawCube(2.2f, 0.1f, 1.2f); // Atap datar
    glPopMatrix();

    // Roda (Hitam)
    glColor3f(0.1f, 0.1f, 0.1f);
    glPushMatrix();
    glTranslatef(-0.7f, -0.45f, 0.45f); // Roda kanan
    glRotatef(360.0f, 0.0f, 1.0f, 0.0f); // Putar agar silinder horizontal
    drawCylinder(0.3f, 0.1f, 16, 1);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-0.7f, -0.45f, -0.55f); // Roda kiri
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
    glTranslatef(0.95f, -0.6f, 0.0f); //penyangga belakang
    glRotatef(90.0f, 0.0f, 0.0f, 90.0f);
    drawCube(0.2f, 0.05f, 0.05f);
    glPopMatrix();

}

// --- 2. Fungsi Menggambar Kursi ---
void drawKursi() {
    glPushMatrix();
    glTranslatef(0.0f, 0.5f, 0.0f);
    glColor3f(0.6f, 0.4f, 0.2f); // Warna kayu

    // Dudukan
    drawCube(0.5f, 0.05f, 0.5f);

    // Kaki-kaki
    glPushMatrix();
    glTranslatef(0.2f, -0.25f, 0.2f);
    drawCube(0.05f, 0.5f, 0.05f);
    glTranslatef(-0.4f, 0.0f, 0.0f);
    drawCube(0.05f, 0.5f, 0.05f);
    glTranslatef(0.0f, 0.0f, -0.4f);
    drawCube(0.05f, 0.5f, 0.05f);
    glTranslatef(0.4f, 0.0f, 0.0f);
    drawCube(0.05f, 0.5f, 0.05f);
    glPopMatrix();

    // Sandaran
    glPushMatrix();
    glTranslatef(0.0f, 0.3f, -0.2f);
    drawCube(0.5f, 0.5f, 0.05f);
    glPopMatrix();

    glPopMatrix();
}

// --- 3. Fungsi Menggambar Meja ---
void drawMeja() {
    glPushMatrix();
    glTranslatef(0.0f, 0.5f, 0.0f);
    glColor3f(0.6f, 0.4f, 0.2f); // Warna kayu

    // Permukaan Meja
    drawCube(1.0f, 0.05f, 1.0f);

    // Kaki-kaki Meja
    glPushMatrix();
    glTranslatef(0.4f, -0.3f, 0.4f);
    drawCube(0.05f, 0.6f, 0.05f);
    glTranslatef(-0.8f, 0.0f, 0.0f);
    drawCube(0.05f, 0.6f, 0.05f);
    glTranslatef(0.0f, 0.0f, -0.8f);
    drawCube(0.05f, 0.6f, 0.05f);
    glTranslatef(0.8f, 0.0f, 0.0f);
    drawCube(0.05f, 0.6f, 0.05f);
    glPopMatrix();

    glPopMatrix();
}

// --- 4. Fungsi Menggambar Lampu Jalan ---
void drawLampuJalan() {
    glPushMatrix();
    glColor3f(0.2f, 0.2f, 0.2f); // Warna tiang gelap

    // Tiang Lampu
    glPushMatrix();
    glTranslatef(-1.0f, -0.04f, 3.0f); // Posisikan tiang agar bagian bawahnya di lantai
    glRotatef(90.0f, 1.0f, 0.0f, 0.0f); // Putar agar silinder berdiri
    drawCylinder(0.1f, 3.0f, 16, 1);
    glPopMatrix();
    
     glPushMatrix();
    glTranslatef(-1.60f, 0.0f, 3.0f); // Posisikan tiang pendek buat lampu
	glRotatef(90.0f, 0.0f, 1.0f, 0.0f); // Putar agar silinder miring
    drawCylinder(0.1f, 0.7f, 16, 1);
    glPopMatrix();

    // Bagian Atas Lampu (Rumah Lampu)
    glPushMatrix();
    glTranslatef(-1.55f, -0.3f, 3.0f);
    glColor3f(1.0f, 1.0f, 0.0f);
    glRotatef(50.0f, 0.0f, 1.0f, 0.0f);
    glutSolidSphere(0.2f, 20, 20); // Bentuk bulat sederhana

    // Bagian Cahaya (visual)
    glColor3f(1.0f, 1.0f, 0.8f); // Kuning terang
    glutSolidSphere(0.2f, 20, 20); // Sumber cahaya visual
    glPopMatrix();

    glPopMatrix();
}

// --- Inisialisasi Pencahayaan ---
void initLighting() {
    glEnable(GL_LIGHTING); // Aktifkan sistem pencahayaan
    glEnable(GL_LIGHT0);   // Aktifkan sumber cahaya 0

    // Cahaya Global (Ambient Light)
    GLfloat global_ambient[] = { 0.2f, 0.2f, 0.2f, 1.0f };
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, global_ambient);

    // Properti Cahaya Lampu Jalan (Light0)
    // Posisi lampu jalan (akan diubah di display func)
    // Diffuse light: warna cahaya yang dipantulkan secara merata
    GLfloat light_diffuse[] = { 1.0f, 1.0f, 0.8f, 1.0f }; // Kuning hangat
    glLightfv(GL_LIGHT0, GL_DIFFUSE, light_diffuse);

    // Specular light: warna cahaya yang dipantulkan sebagai sorotan
    GLfloat light_specular[] = { 1.0f, 1.0f, 1.0f, 1.0f }; // Putih
    glLightfv(GL_LIGHT0, GL_SPECULAR, light_specular);

    // Material default untuk semua objek
    GLfloat material_ambient[] = { 0.5f, 0.5f, 0.5f, 1.0f };
    GLfloat material_diffuse[] = { 0.8f, 0.8f, 0.8f, 1.0f };
    GLfloat material_specular[] = { 0.9f, 0.9f, 0.9f, 1.0f };
    GLfloat material_shininess = 30.0f; // Tingkat kilau

    glMaterialfv(GL_FRONT, GL_AMBIENT, material_ambient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, material_diffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, material_specular);
    glMaterialf(GL_FRONT, GL_SHININESS, material_shininess);

    glEnable(GL_COLOR_MATERIAL); // Memungkinkan warna objek memengaruhi pencahayaan
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE); // Warna objek memengaruhi ambient dan diffuse
}

// --- Fungsi Utama untuk Menggambar Scene ---
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // --- Mengatur Kamera (Orbiting) ---
    glTranslatef(0.0f, 0.0f, -cameraDistance);
    glRotatef(cameraAngleX, 1.0f, 0.0f, 0.0f);
    glRotatef(cameraAngleY, 0.0f, 1.0f, 0.0f);

    glEnable(GL_DEPTH_TEST); // Aktifkan 3D depth

    // --- Mengatur Posisi Lampu Jalan (Sumber Cahaya) ---
    // Posisi cahaya harus ditentukan setelah transformasi kamera
    // karena light source akan ikut bergerak bersama view
    // (jika kita ingin cahaya tetap di posisi dunia absolut, kita harus set position sebelum camera transform)
    GLfloat light_position[] = { 3.0f, 3.5f, -2.0f, 1.0f }; // Posisi lampu jalan
    glLightfv(GL_LIGHT0, GL_POSITION, light_position);

    // --- Lantai (Sederhana) ---
    glColor3f(0.4f, 0.4f, 0.4f); // Abu-abu gelap
    glPushMatrix();
    glTranslatef(0.0f, -0.05f, 0.0f);
    drawCube(10.0f, 0.1f, 10.0f);
    glPopMatrix();


    // --- Menyusun Objek di Scene ---

    // Gambar Lampu Jalan
    glPushMatrix();
    glTranslatef(light_position[0], light_position[1] - 0.5f, light_position[2]); // Geser sedikit ke bawah agar lampu pas
    drawLampuJalan();
    glPopMatrix();

    // Gambar Gerobak
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 0.0f);
    drawGerobak();
    glPopMatrix();

    // Gambar Meja
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 2.0f); // Di depan gerobak
    drawMeja();
    glPopMatrix();

    // Gambar Kursi 1
    glPushMatrix();
    glTranslatef(-1.0f, 0.0f, 2.0f); // Di samping meja
    drawKursi();
    glPopMatrix();

    // Gambar Kursi 2
    glPushMatrix();
    glTranslatef(1.0f, 0.0f, 2.0f); // Di samping meja lainnya
    drawKursi();
    glPopMatrix();

    glutSwapBuffers();
}

// --- Fungsi Reshape (saat jendela diubah ukurannya) ---
void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0f, (float)w / (float)h, 0.1f, 100.0f);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

// --- Fungsi Mouse untuk Interaksi Kamera (drag untuk putar) ---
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
    if (mouseButton == GLUT_LEFT_BUTTON) { // Putar kamera
        cameraAngleY += (x - lastMouseX) * 0.5f;
        cameraAngleX += (y - lastMouseY) * 0.5f;
    } else if (mouseButton == GLUT_RIGHT_BUTTON) { // Zoom kamera
        cameraDistance -= (y - lastMouseY) * 0.1f;
        if (cameraDistance < 1.0f) cameraDistance = 1.0f;
    }
    lastMouseX = x;
    lastMouseY = y;
    glutPostRedisplay(); // Minta GLUT untuk menggambar ulang
}

// --- Fungsi Keyboard untuk Reset Kamera ---
void keyboard(unsigned char key, int x, int y) {
    if (key == 'r' || key == 'R') { // Reset kamera
        cameraAngleX = 20.0f;
        cameraAngleY = -45.0f;
        cameraDistance = 15.0f;
        glutPostRedisplay();
    }
}

// --- Fungsi Inisialisasi OpenGL ---
void initGL() {
    glClearColor(0.7f, 0.8f, 1.0f, 1.0f); // Warna langit biru muda
    glShadeModel(GL_SMOOTH); // Interpolasi warna dan normal halus
    glEnable(GL_NORMALIZE);  // Penting untuk penskalaan objek agar normal tetap benar
    initLighting();          // Inisialisasi pencahayaan
}

// --- Fungsi Main ---
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("TB kelompok 10");

    initGL();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMouseFunc(mouse);
    glutMotionFunc(motion);
    glutKeyboardFunc(keyboard);

    glutMainLoop();
    return 0;
}
