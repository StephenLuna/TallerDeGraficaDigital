/* Figura 9: TrianguloAZUL.cpp 
   Tal como indica el título del programa, el siguiente código (diseño OpenGL)
   dibuja y muestra ante el usuario un triángulo cuyo relleno es de color azul */

#include <GL/glut.h> /* NECESARIA para la creación espacial gráfica 2D o 3D */

/* Variables Globales (actualizables 
   durante la ejecución del programa) */
GLfloat colorActual[4] = { 0.0, 0.0, 1.0, 1.0 }; // originalmente, el triángulo estará en color "azul"

/* --->> Diseño General de Funciones --->> */
void prepararManoDeObra(void);
void construirTriangulo(void);
void cambiarColor(unsigned char tecla, int x, int y);

/* ejecuta el programa */
int main (int argc, char * argv []) {
	/* inicio del toolKit GLUT y generación de ventanas */
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_SINGLE | GLUT_RGBA);
	glutInitWindowPosition(550, 550);
	glutInitWindowSize(800, 850);
	glutCreateWindow("TrianguloAzul_y_OtrosColores");

	prepararManoDeObra();				 // proporciona el plano de trabajo (el lienzo)
	glutDisplayFunc(construirTriangulo); // redibuja o gestiona la pantalla
	glutKeyboardFunc(cambiarColor);      // producción de evento específico: teclado

	/* función que ejecuta cíclicamente 
	   las funciones callbacks para la 
	   generación de eventos */
	glutMainLoop();

	return 0;
} /* fin de la función main */


/* >>> Diseño e Implementación de las Funciones Definidas >>> */

/* crea la ventana (pantalla digital) para 
mostrar al ojo del espectador el escenario */
void prepararManoDeObra(void) {
	glClearColor(0.0, 1.0, 0.7, 1.0);
	glClear(GL_COLOR_BUFFER_BIT);
	
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluOrtho2D(-700, 700, -700, 700);
} // fin de la función prepararManoDeObra

/* configuración específica para el diseño de un triángulo y sus colores predefinidos */
void construirTriangulo(void) {
	/* Construye el triángulo */
	glBegin(GL_POLYGON);
		/* pinta un color determinado, según la acción del usuario */
		glColor4fv(colorActual);
		glVertex2f(0.0, 550);
		glVertex2f(200, 0.0);
		glVertex2f(-200, 0.0);
	glEnd();

	glFlush();
} // fin de la función construirTriangulo

/* cambia un determinado color, según la petición del usuario */
void cambiarColor(unsigned char tecla, int x, int y) {
	if ( ( tecla == 'a' ) || ( tecla == 'A' ) ) { /* El color actual del triángulo: AZUL */
		//          R                G
		colorActual[0] = 0.0; colorActual[1] = 0.0;
		//			B				 A
		colorActual[2] = 1.0; colorActual[3] = 1.0;
	}

	if ( ( tecla == 'g' ) || ( tecla == 'G' ) ) { /* activa el color nuevo: AZUL GRIS */
		//          R                G
		colorActual[0] = 0.5; colorActual[1] = 0.8;
		//			B				 A
		colorActual[2] = 1.0; colorActual[3] = 1.0;
	}

	if ( ( tecla == 'n' ) || ( tecla == 'N' ) ) { /* pinta un nuevo color al triángulo: NARANJA */
		//          R                G
		colorActual[0] = 1.0; colorActual[1] = 0.6;
		//			B				 A
		colorActual[2] = 0.5; colorActual[3] = 1.0;
	}

	// Reinicia el redibujado (muestra el 
	// nuevo color del triángulo forzosamente)
	glutPostRedisplay(); 
} // fin de la función cambiarColor