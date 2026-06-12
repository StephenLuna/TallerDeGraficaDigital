/* E7_Humanoide.cpp */ 

#include <iostream>
#include <GL/glut.h>
#include <math.h>
#include <stdlib.h>

/* --- Medidas del Cuerpo Humano --- */

// Figura del Ser Humano
#define BODY_HEIGHT 4.0
#define BODY_WIDTH  2.5
#define BODY_LENGTH 1.0

// Brazos
#define ARM_HEIGHT 3.5
#define ARM_WIDTH  1.0
#define ARM_LENGTH 1.0

// Piernas
#define LEG_HEIGHT  4.5
#define LEG_WIDTH   1.0
#define LEG_LENGTH  1.0

// Sienes
#define HEAD_RADIUS 1.1

// Gorra tipo boina
constexpr float RADIO_X      = 3.5;
constexpr float RADIO_Y      = 8.5;
constexpr int   NUM_VERTICES = 50;
constexpr float PI           = 3.1416;

void paintNowTheHumanBoy(void);
void recibirUtensilios(void);
void graficaSombreroNapoliano(void);


/* Arranque Inicial para la Ejecución del Programa (Turn ON the T.V., please) */
int main (int argc, char * argv []) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGBA | GLUT_DEPTH);
    glutInitWindowPosition(50, 50);
    glutInitWindowSize(500, 500);
    glutCreateWindow("HUMANOIDE");

    recibirUtensilios();

    glutDisplayFunc(paintNowTheHumanBoy);

    glutMainLoop();
    
} /* fin de la función main (principal) */

void recibirUtensilios(void) {
    glClearColor(0.0, 0.0, 0.0, 0.0);
    glClearDepth(1.0);

    glEnable(GL_DEPTH_TEST);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, 1.0, 1.0, 100.0); // 60°, aspecto = 1.0 (desigual), Znear = 1.0, Zfar = 100.0
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

} // fin de la función recibirUtensilios

void graficaSombreroNapoliano(void) {
    float angulo = 0.0;
    float coordenada_x;
    float coordenada_y;

    glBegin(GL_TRIANGLE_FAN);
        glColor4f(0.5, 0.1, 1.0, 1.0);

        for (int vertice = 0; vertice < NUM_VERTICES; ++vertice) {
            angulo = (2 * PI) * ((float)vertice / (float)NUM_VERTICES);

            coordenada_x = RADIO_X * cosf(angulo);
            coordenada_y = RADIO_Y * sinf(angulo);

            glVertex3f(coordenada_x, coordenada_y, 0.0);
        }
    glEnd();

} // fin de la función graficaSombreroNapoliano

void paintNowTheHumanBoy(void) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glTranslatef(0.0, 0.0, -16.0);
    glTranslatef(0, BODY_HEIGHT / 2, 0);

    // Dibujamos el cuerpo
    glPushMatrix();
        glScalef(BODY_WIDTH, BODY_HEIGHT, BODY_LENGTH);
        glColor3f(0.0, 0.3, 0.8);
        glutSolidCube(1);
    glPopMatrix();

    // Dibujamos el brazo derecho
    glPushMatrix();
        glTranslatef(-(BODY_WIDTH) / 2, (BODY_HEIGHT - ARM_HEIGHT) / 2, 0);
        glTranslatef(0, ARM_HEIGHT / 2, 0);
        glRotatef(-30, 0, 0, 1);
        glTranslatef(0, -ARM_HEIGHT / 2, 0);

        glPushMatrix();
            glScalef(ARM_WIDTH, ARM_HEIGHT, ARM_LENGTH);
            glutSolidCube(1);
        glPopMatrix();

        // ya tenemos el brazo... la mano
        glTranslatef(0, -(ARM_HEIGHT + ARM_WIDTH) / 2, 0);
        glColor3f(1, 0.6, 0.6);
        glScalef(ARM_WIDTH, ARM_WIDTH, ARM_LENGTH);
        glutSolidCube(1);
    glPopMatrix();

    // Dibujamos el brazo izquierdo
    glColor3f(0.0, 0.3, 0.8);
    glPushMatrix();
        glTranslatef((BODY_WIDTH) / 2, (BODY_HEIGHT - ARM_HEIGHT) / 2, 0);
        glTranslatef(0, ARM_HEIGHT / 2, 0);
        glRotatef(30, 0, 0, 1);
        glTranslatef(0, -ARM_HEIGHT / 2, 0);

        glPushMatrix();
            glScalef(ARM_WIDTH, ARM_HEIGHT, ARM_LENGTH);
            glutSolidCube(1);
        glPopMatrix(); // ya tenemos el brazo... la mano

        glTranslatef(0, -(ARM_HEIGHT + ARM_WIDTH) / 2, 0);
        glColor3f(1, 0.6, 0.6);
        glScalef(ARM_WIDTH, ARM_WIDTH, ARM_LENGTH);
        glutSolidCube(1);
    glPopMatrix();

    //Dibujamos la pierna derecha
    glColor3f(0.0, 0.3, 0.8);
    glPushMatrix();
        glTranslatef(-(BODY_WIDTH - LEG_WIDTH) / 2, -(BODY_HEIGHT + LEG_HEIGHT) / 2, 0);

        glPushMatrix();
            glScalef(LEG_WIDTH, LEG_HEIGHT, LEG_LENGTH);
            glutSolidCube(1); 
        glPopMatrix(); // ahora el píe

        glTranslatef(0, -(LEG_HEIGHT + LEG_WIDTH) / 2, LEG_LENGTH);
        glColor3f(0.3, 0.4, 0.4);
        glScalef(LEG_WIDTH, LEG_WIDTH, LEG_LENGTH * 2);
        glutSolidCube(1);
    glPopMatrix();

    //Dibujamos la pierna izquierda
    glColor3f(0.0, 0.3, 0.8);
    glPushMatrix();
        glTranslatef((BODY_WIDTH - LEG_WIDTH) / 2, -(BODY_HEIGHT + LEG_HEIGHT) / 2, 0);

        glPushMatrix();
            glScalef(LEG_WIDTH, LEG_HEIGHT, LEG_LENGTH);
            glutSolidCube(1);
        glPopMatrix(); // ahora el píe

        glTranslatef(0, -(LEG_HEIGHT + LEG_WIDTH) / 2, LEG_LENGTH);
        glColor3f(0.3, 0.4, 0.4);
        glScalef(LEG_WIDTH, LEG_WIDTH, LEG_LENGTH * 2);
        glutSolidCube(1);
    glPopMatrix();

    // Dibujamos la cabeza
    glColor3f(1, 0.6, 0.6);
    glPushMatrix();
        glTranslatef(0, ( BODY_HEIGHT / 2 + HEAD_RADIUS * 3 / 4 ) + 2.0, 0); // 0.0 = x, 2.825 = y, z = 0.0
        glTranslatef(0.1, -0.75, 0.0);

        glutSolidSphere(HEAD_RADIUS, 10, 10);
    glPopMatrix();
    
    // ==== NUEVAS PRIMITIVAS (CAMBIOS ACTUALIZADOS) ==== 

    glPushMatrix(); /* inicia la construcción del cuello */
        glColor3f(1, 0.6, 0.6);

        glTranslatef(-0.73, BODY_HEIGHT / 2 + HEAD_RADIUS * 3 / 4, 0.0);
        glScalef(0.5, 0.5, 0.5);
        glTranslatef(0.0, -0.35, 0.0);

        glBegin(GL_POLYGON);
            glVertex3f(-0.2, 1.0, 0.0);  glVertex3f(3.5, 1.0, 0.0);
            glVertex3f(3.5, -1.0, 0.0);  glVertex3f(-0.2, -1.0, 0.0);
        glEnd();
    glPopMatrix();

    glPointSize(9.55);
    glLineWidth(2.2);

    glDisable(GL_DEPTH_TEST);
    glEnable(GL_LINE_SMOOTH);

    /* Construcción de anteojos o lentes de contacto */
    glColor4f(0.0, 0.0, 0.0, 1.0);
    glBegin(GL_POINTS);
        glVertex3f(-0.35, 4.5, 0.0);
        glVertex3f(0.375, 4.5, 0.0);
    glEnd();

    /* linea horizontal de los anteojos */
    glColor4f(0.0, 0.0, 0.0, 1.0);
    glBegin(GL_LINES);
        glVertex3f(-0.25, 4.5, 0.0);
        glVertex3f(0.29, 4.5, 0.0);
    glEnd();
 
    glPushMatrix(); /* dibuja ahora la boca (una sonrisa a flor de labios) */
        glColor4f(0.8, 0.1, 0.0, 1.0);

        glTranslatef(0.1, 4.35, 0.0);
        glRotatef(-235, -1.0, 1.0, 0.0);
        glScalef(0.5, 0.55, 0.45);
        
        glBegin(GL_LINES);
            glVertex3f(1.5, 1.0, 0.0);
            glVertex3f(1.3, 0.0, 0.0);
        glEnd();
    glPopMatrix();

    glPushMatrix(); /* Opcional: diseña o dibuja una gorra */
        glTranslatef(0.12, 5.85, 0.0);
        glRotatef(205, 8.5, 10.0, 0.0);
        glScalef(0.25, 0.25, 0.25);

        graficaSombreroNapoliano();
    glPopMatrix();

    glFlush();

} // fin de la función paintNowTheHumanBoy