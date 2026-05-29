/* Figura 10: Triangulo_GLFlat.cpp
   El diseño del código posee las mismas rutinas y fundamentos a los anteriores triángulos,
   creados en el ambiente o entorno gráfico de OpenGL, salvo que ahora se da la primera
   utilización a la función gráfico de glShadeModel() cuyos dos posibles parámetros se 
   da a conocer GL_FLAT, el cual activa un color concreto para el rellenado del triángulo
   o figura geométrica */ 

#include <GL/glut.h> /* Biblioteca Estándar de OpenGL */ 

/* :::Diseño de Funciones en su Forma General::: */
void iniciarAmbienteGrafico(void);
void crearTriangulo2D(void);

/* Da inicio a la ejecución del programa 
   y espacio visual gráfico 2D */
int main (int argc, char * argv []) {
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_SINGLE | GLUT_RGBA);
	glutInitWindowPosition(250, 250);
	glutInitWindowSize(800, 650);
	glutCreateWindow("Triangulo_ShadeModel_FLAT");

	iniciarAmbienteGrafico();
	glutDisplayFunc(crearTriangulo2D);

	glutMainLoop();

	return 0;
} /* fin de la función 'main' */

/* ==== Mecanismo Fundamental y Real de Funciones Definidas ==== */

/* determina el sistema de coordenadas cartesiano
   y la inicialización de la ventana o pantalla digital */
void iniciarAmbienteGrafico(void) {
	glClearColor(0.7, 0.3, 1.0, 1.0); // el fondo de pantalla establecerá en color morado fuerte (aprox.)
	glClear(GL_COLOR_BUFFER_BIT);     // limpieza del lienzo (blanco y límpido)

	/* Transformación de Gráficas */
	glMatrixMode(GL_PROJECTION);      // Matriz de Proyección: Ortogonal 2D
	glLoadIdentity();				  // establece el estado actual del objeto
	gluOrtho2D(-300, 300, -300, 300); // define el sistema de coordenadas para espacio 2D
} // fin de la función iniciarAmbienteGrafico

/* */
void crearTriangulo2D(void) {
	glShadeModel(GL_FLAT); // Obliga a activar el último parámetro en color verde

	/* Constuye o dibuja el triángulo (2D) */
	glBegin(GL_TRIANGLES);
		glColor3f(0.0, 0.0, 1.0);
		glVertex2f(85.5, 150.0);

		glColor3f(1.0, 0.0, 0.0);
		glVertex2f(200,  0.0);

		glColor3f(0.0, 1.0, 0.0);
		glVertex2f(20.5, 0.0);
	glEnd();

	/* indica a OpenGL no espear y ejecutar súbitamente 
	   sus funciones correspondientes */
	glFlush();
} // fin de la función crearTriangulo2D
