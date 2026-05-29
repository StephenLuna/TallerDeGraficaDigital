/* Figura 7: Triangulo.cpp 
   El programa habilita funciones gráficos correspondientes a la biblioteca GLUT de OpenGl
   e implementa operaciones específicas para la creación de ventanas, colores, primitivas 
   (figuras geométricas), el cual diseña o dibuja un triángulo respectivamente */

#include <GL/glut.h> // Biblioteca gráfica estándar de OpenGL

/* ::---:: Diseño Abstracto y General de Funciones (Prototipado) ::---:: */
void traerLienzoDigital(void);
void construirTriangulo(void);

/* Arranque inicial para la ejecución de programa 
   (like the ON button on the TV) */
int main (int argc, char * argv []) {
	/* Creación de Ventana */
	glutInit(&argc, argv); // ejecución inicial del Toolkit GLUT
	/* Genera el sistema de ventanas con dos opciones : un solo buffer y colores en formato RGBA */ 
	glutInitDisplayMode(GLUT_SINGLE | GLUT_RGBA); 
	glutInitWindowPosition(150, 150);    // posición de Ventana 
	glutInitWindowSize(500, 500);        // tamaño o medida específica de la ventana (anchura x altura: X y Y)
	glutCreateWindow("MyFirstTriangle"); // necesaria para desplegar correctamente la pantalla y escena ilustrada

	traerLienzoDigital();
	glutDisplayFunc(construirTriangulo); // redibuja y muestra el triángulo

	/* ejecuta todas las funciones callback invocadas */
	glutMainLoop(); 

	return 0;
} /* fin de la función 'main' */

/* ==== Implementación Real de Funciones ==== */

/* Crea el lienzo o pantalla digital para crear obras animadas */
void traerLienzoDigital(void) {
	glClearColor(1.0, 0.5, 1.0, 1.0); // Establece el fondo de pantalla en color rosado (aprox.)

	/* Transformación de Matrices */
	glMatrixMode(GL_PROJECTION);     // Matriz de Proyección (efectos visuales)
	glLoadIdentity();				 // carga el estado actual del objeto
	gluOrtho2D(-500.0, 500.0, -500.0, 500.0); // define el sistema de coordenas cartesiano en campo 2D (X, Y)

} // fin de la función traerLienzoDigital

/* A través del lienzo (cuadro vacío) dibuja o diseña el triángulo */
void construirTriangulo(void) {
	glClear(GL_COLOR_BUFFER_BIT);
	
	/* Inicia a construir la figura geométrica: Triángulo */
	glBegin(GL_TRIANGLES);
		glColor4f(0.0, 0.3, 0.3, 1.0); // define en formato RGBA el color para el triángulo (verde oscuro aprox.)
		glVertex2f( 0.0,    500.0);    // primer  vértice
		glVertex2f(-500.0, -500.0);    // segundo vértice
		glVertex2f( 500.0, -500.0);    // tercer  vértice
	glEnd();

	glFlush(); // no esperes y ejecuta todas tus operaciones gráficas necesarias

} // fin de la función construirTriangulo