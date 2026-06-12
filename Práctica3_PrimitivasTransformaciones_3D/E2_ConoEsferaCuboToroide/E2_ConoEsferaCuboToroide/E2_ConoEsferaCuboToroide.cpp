/* Programa: E2_ConoEsferaCuboToroide.cpp
   Semejante al programa o diseño anterior (véase problema o ejercicio (1))
   se utilizan nuevamente las primitivas definidas e integradas por OpenGL
   que permiten usar figuras completamente tridimensionales (visión 3D),
   no obstante, realizando transformaciones gráficos para tales comportamientos.
   
   Asimismo, se dibuja o grafica el sistema de coordenadas para el mundo tridimensional,
   esto es, ejes localizados en X, Y y Z */

#include <iostream>  // Biblioteca Estándar para operaciones de E/S de C++
#include <GL/glut.h> // Biblioteca Estándar gráfica para manipulación de matrices y modelos gráficos

// ::--:: Diseño Abstracto para Mecanismos del Programa (Funciones/Comportamiento) ::--:: 

void redimensionarLaPantalla(int w, int h);
void preparaLasHerramientas(void);
void crearFigurasAlambradas(void);
void dibujarSistemasCoordenadas(void);


/* inicia la ejecución del programa (idéntico a encender la T.V.) */
int main (int argc, char * argv []) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
    glutInitWindowPosition(100, 50);
    glutInitWindowSize(1200, 850);
    glutCreateWindow("CuatroPrimitivas_Alambradas");

    preparaLasHerramientas();

    glutReshapeFunc(redimensionarLaPantalla);
    glutDisplayFunc(crearFigurasAlambradas);

    glutMainLoop();

} /* fin de la función main (principal) */


// ====== Implementación Real a Mecanismos Realizados por el Programa (Funciones) ====== 

/* realiza ajustes necesarios cuando la ventana puede ser
   maximizada o minimizada, según la medida de la pantalla
   representada siempre a través de píxeles (anchura x altura) */
void redimensionarLaPantalla(int w, int h) {
    // establece '1' a la altura de la pantalla 
    // para evitar divisiones por cero
    if ( h == 0 ) h = 1; 

    // de otro modo: determina su aspecto en relación a su anchura y altura correspondiente
    GLdouble aspecto = (GLdouble)w / (GLdouble)h;

    glViewport(0, 0, w, h); // Área rectangular de la pantalla (porción del dibujado)

    glMatrixMode(GL_PROJECTION); /* Aplica transformaciones de proyección */
    glLoadIdentity(); // carga inmediata de objetos (matrices)

    /* configura la proyección ortogonal, según al dimensión de la ventana */
    if ( w <= h ) {
        glOrtho(-2.5 * aspecto, 2.5 * aspecto, -2.5, 2.5, -10.0, 10.0);
    }
    else {
        glOrtho(-2.5, 2.5, -2.5 * aspecto, 2.5 * aspecto, -10.0, 10.0);
    }

    glMatrixMode(GL_MODELVIEW); /* Aplica transformaciones de modelado */
    //glLoadIdentity(); // nuevamente carga la matriz de identidad para forzar la vista de la figura

} // fin de la función redimensionarLaPantalla

/* activa valores o parámetros predefinidos de OpenGL,
   según la utilidad del espacio gráfico 3D */
void preparaLasHerramientas(void) {
    glClearColor(0.1, 0.1, 0.5, 1.0); // aplica un color específico para la pantalla (lienzo)
    
    glEnable(GL_DEPTH_TEST); // activa el estado o buffer de profundidad (ocultación de figuras)

} // fin de la función preparaLasHerramientas

/* determina los puntos o vértices para dibujar el espacio tridimensional,
   según sus coordenadas o ejes definidos */
void dibujarSistemasCoordenadas(void) {
    // asigna un grosor específico para las líneas dibujadas en la pantalla (Ejes X y Y)
    glLineWidth(3.3); 

    glBegin(GL_LINES); /* grafica el plano cartesiano tradicional (2D) */
        glColor4f(0.0, 0.0, 0.0, 1.0);

        // Coordenadas en Eje Y+
        glVertex3f(0.0, 6.36, 0.0);
        glVertex3f(0.0, 0.0,  0.0);

        // Coordenadas en Eje Y-
        glVertex3f(0.0, -6.36, 0.0);
        glVertex3f(0.0,  0.0,  0.0);

        // Coordenadas en Eje X+ y X-
        glVertex3f( 6.36, 0.0, 0.0);
        glVertex3f(-6.36, 0.0, 0.0);
    glEnd();

    // asigna un grosor específico para las líneas dibujadas en la pantalla (Eje Z+ y Z-)
    glLineWidth(2.3); 

    glEnable(GL_LINE_STIPPLE); // tranforma las siguientes líneas
    glLineStipple(1, 0x0FF);   // en líneas rayadas
    glEnable(GL_LINE_SMOOTH);  // suaviza su tono

    glBegin(GL_LINES); /* grafica ahora el último plano (el espacio tridimensional) */
        glColor4f(0.5, 0.2, 0.4, 1.0);

        // Coordenadas en Eje Z-
        glVertex3f(-25.36, -65.0, 0.0);
        glVertex3f(0.0, 0.0, 0.0);

        // Coordenadas en Eje Z+
        glVertex3f(0.0, 0.0, 0.0);
        glVertex3f(25.36, 65.0, 0.0);
    glEnd();

    /* desactiva los estados anteriormente activos 
       para evitar ambigüedades */
    glDisable(GL_LINE_STIPPLE);
    glDisable(GL_LINE_SMOOTH);

} // fin de la función dibujarSistemasCoordenadas

void crearFigurasAlambradas(void) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    dibujarSistemasCoordenadas();

    /* inicia a construir (dibujar) las cuatro figuras geométricas
       solicitadas: Cono, Esfera, Cubo, Toroide */

    glPushMatrix();
        glColor4f(0.1, 0.7, 0.5, 1.0);

        glScalef(0.3, 0.3, 0.3);
        glTranslatef(-4.5, 5.0, 0.0);
        glRotatef(250, 2.0, 2.5, 1.5);
  
        glutWireCone(2.3, 4.5, 25, 10);
    glPopMatrix();

    glPushMatrix();
        glColor4f(0.4, 0.3, 0.3, 1.0);

        glRotatef(75, 2.0, 5.0, 3.5);
        glTranslatef(3.5, 0.0, 0.0);

        glutWireSphere(0.5, 9.5, 15);
    glPopMatrix();

    glPushMatrix();
        glColor4f(0.8, 0.8, 1.0, 1.0);

        glTranslatef(-2.0, -2.7, 0.0);
        glRotatef(185, 5.0, 5.0, -2.0);

        glutWireCube(0.75);
    glPopMatrix();

    glPushMatrix();
        glColor4f(0.5, 0.9, 1.0, 1.0);

        glTranslatef(1.5, -2.7, 0.0);
        glRotatef(255, 4.5, 8.5, 5.0);

        glutWireTorus(0.4, 0.3, 6.5, 15);
    glPopMatrix();

    glutSwapBuffers(); // evita los parpadeos proporcionados por la pantalla y fuerza el dibujado

} // fin de la función crearFigurasAlambradas