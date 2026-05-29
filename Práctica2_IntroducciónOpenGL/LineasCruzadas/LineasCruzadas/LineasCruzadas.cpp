/* Programa: LineasCruzadas.cpp 
   El diseño del código opera mediante acciones o funciones de 
   la biblioteca gráfica OpenGL, el cual permite la manipulación
   de gráficos (objetos bidimensional o tridimensionales) en un espacio 
   o entorno específico. En nuestro caso, 2D.
   
   El programa construye (dibuja) líneas perpendiculares y 
   determina un punto o eje central para ser que éstas mismas sean cruzadas */ 

#include <GL/glut.h> // Biblioteca gráfica estándar de OpenGL (necesaria)

/* --- Diseño Abstracto de Funciones (Prototipado) --- */
void iniciarCuadroDeObra(void);
void crearObraMaestra(void);

/* inicia la ejecución del programa */
int main (int argc, char * argv []) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGBA);
    glutInitWindowPosition(100, 100);
    glutInitWindowSize(800, 900);
    glutCreateWindow("LineasCruzadas");

    iniciarCuadroDeObra();
    glutDisplayFunc(crearObraMaestra);
    glutMainLoop();

    return 0; /* indica al programa finalización exitosa */

} /* fin de la función 'main' */

/* comienza a crear el lienzo o plano de trabajo */
void iniciarCuadroDeObra(void) {
    glClearColor(0.6, 0.6, 1.0, 1.0); // pinta el fondo de pantalla en color morado

    glLineWidth(3.5); // aumenta el número de grosor para cada línea dibujada

    /* Transformación de Matrices */
    glMatrixMode(GL_PROJECTION);      // Modelo de Proyección (tipo ortogonal)
    glLoadIdentity();                 // carga la matriz (estado actual del objeto)
    gluOrtho2D(-500, 500, -500, 500); // define el sistemas de coordenadas cartesiano (rango: X = [-500, 500]; Y = [-500, 500])

} // fin de la función iniciarCuadroDeObra

/* */
void crearObraMaestra(void) {
    glClear(GL_COLOR_BUFFER_BIT);

    /* Construcción de Primitivas: lineas */
    glBegin(GL_LINES);
        // pinta las líneas en color negro
        glColor4f(0.0, 0.0, 0.0, 0.0); 
        glVertex2f(-500, -500); glVertex2f(300,  500); // primera línea
        glVertex2f(-500,  500); glVertex2f(500, -500); // segunda línea
        glVertex2f(-500,  55);  glVertex2f(500,  55);  // tercera línea
    glEnd();

    /* indica a OpenGl ejecutar las instrucciones (funciones) 
       indicadas y no entrar en modo de espera */ 
    glFlush(); 

} // fin de la función crearObraMaestra