/* Figura 11: TrianguloInterpolado.cpp
   El programa utiliza, en esta repetida ocasión,
   las mismas funcionalidades o técnicas para 
   la construcción de un triángulo específico.
   
   Sin embargo, se considera el uso especial de
   la variable predefinida (valores constantes) de OpenGl
   llamada 'GL_SMOOTH' cuyo estado configura o activa la
   interpolación de colores definidos */

#include <GL/glut.h> /* Biblioteca Estándar Gráfico de OpenGL */

void todoEnUnMismoLienzo(void);

/* la función main inicia la ejecución del programa (entorno gráfico) */
int main (int argc, char * argv []) {
	/*
		inicializa el toolkit GLUT de OpenGL
		y posteriormente define y construye 
		la ventana para mostrar la figura (triángulo)
	*/
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_SINGLE | GLUT_RGBA);
	glutInitWindowPosition(450, 450);
	glutInitWindowSize(500, 650);
	glutCreateWindow("InterpolaciónDeTriángulos");

	glutDisplayFunc(todoEnUnMismoLienzo); // Redibuja

	glutMainLoop(); // Hace el llamdo de funciones callback repetidas veces
	
	return 0;
} /* fin de la función main */

/* Dibuja o despliega un triángulo mediante la
   interpolación de colores (GL_SMOOTH) */
void todoEnUnMismoLienzo(void) {
	glClearColor(1.0, 0.5, 0.5, 1.0); // Establece el fondo de pantalla en color 'semi-rosado'
	glClear(GL_COLOR_BUFFER_BIT);     // Limpia el buffer (la pantalla, a la cual será dibujada)

	// Activa la interpolación de colores para cada vértice definido
	glShadeModel(GL_SMOOTH); 
	/* inicia la construcción del triángulo */
	glBegin(GL_TRIANGLES);
		/*
			NOTA: dado que no es utilizado la función glOrtho o gluOrtho2D,
			por defecto, OpenGL trata o dibuja (de manera no visible) un 
			plano cartesiano cuyas coordenadas están definidas siempre
			en el rango [-1, 1] tanto para el eje X, como en el eje Y
		*/
		glColor4f(0.0, 0.0, 1.0, 1.0); glVertex2f( 0.0,  1.0);
		glColor4f(1.0, 0.0, 0.0, 1.0); glVertex2f( 1.0, -1.0);
		glColor4f(0.0, 1.0, 0.0, 1.0); glVertex2f(-1.0, -1.0);
	glEnd();

	glFlush();
} // fin de la función todoEnUnMismoLienzo
