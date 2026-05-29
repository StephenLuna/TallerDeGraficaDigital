/* Figura 8: Cuadrado.cpp 
   Semejante a la **figura 7** cuya figura geométrica muestra un determinado triángulo,
   el siguiente programa (operación y modelo) dibuja y despliega un cuadrado específico */

#include <GL/glut.h>  // Biblioteca gráfica propia de OpenGL (explícita)

/**** Diseño Abstracto de Funciones [vista general] ****/
void establecerLienzoDigital(void);
void crearCuadradoEnElLienzo(void);

/* Arranque inicial para la ejecución del programa (Entorno Gráfico) */
int main (int argc, char * argv []) {
    glutInit(&argc, argv);
    glutInitWindowPosition(150, 150);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Cuadrado_Figura_8");

    establecerLienzoDigital();
    glutDisplayFunc(crearCuadradoEnElLienzo);

    glutMainLoop();

    return 0;
} /* fin de la función 'main' */

/* ====== Implementación y Mecanismo Real de Funciones ====== */

/* ayuda a crear o preparar la pantalla o espacio digital */
void establecerLienzoDigital(void) {
    glClearColor(0.0, 0.8, 0.8, 1.0); // pinta el fondo del lienzo en color verde agua
 
    /* NOTA: El propio lienzo (ventana) posee un plano cartesiano predefinido
       y por lo general, en un ambiente 2D; por tanto, al no crear coordenadas
       mediante la función "ortho", OpenGL decide crear un sistema de coordenadas
       para tales casos
    */

    glClear(GL_COLOR_BUFFER_BIT);  /* Limpieza de Pantalla (obra en blanco) */
    glColor4f(0.2, 0.3, 1.0, 1.0); // Rellena el cuadrado en color azul fuerte (aprox.)
} // fin de la función establecerLienzoDigital

/* diseña y construye el cuadrado, según coordenadas especificadas */
void crearCuadradoEnElLienzo(void) {
    /* Prepara el objeto o figura geométrica: cuadrado */
    glBegin(GL_QUADS);
        /* Por defecto, la pantalla digital siempre estará
           en coordenadas predefinidas en un rango de [-1, 1] (eje X) 
           y [-1, 1] (eje Y) */
        glVertex2f(-0.5, 0.0); glVertex2f( 0.3, 0.0);
        glVertex2f(0.3,  0.6); glVertex2f(-0.5, 0.6);
    glEnd();

    // Obliga a OpenGL no esperar y ejecutar 
    // en cuanto antes sus operaciones
    glFlush(); 
} // fin de la función crearCuadradoEnElLienzo
