/* Programa: E1_TeteraSolidaAlambre.cpp
   Mediante nuevas primitivas que ofrece la misma y extensa biblioteca GLUT de OpenGL,
   es posible construir (sin el uso de la estructura tradicional 'glBegin()' y 'glEnd()')
   figuras u objetos completamente tridimensionales, aplicando sólidez y esquemas 
   (conocido por el vulgo, como "alambrados"); sin embargo, es necesario aplicar
   técnicas o transformaciones para obtener su ambiente 3D gráfico. 
   
   A continuación, se muestra el diseño del código: */

#include <iostream>  /* Biblioteca Estándar para funcionalidades de E/S de C++ */
#include <GL/glut.h> /* Biblioteca Estándar que habilita la manipulación de gráficos (3D) entre diferentes niveles */

bool  activarSolidez = false;
float angulo         = 0.0;
float magnitud_X	 = 1.0;
float magnitud_Y     = 1.0;

void configurarLienzoVirtual(void);
void ejecutarRedimensionamiento(int anchura, int altura);

void pintaLaObraFamosa(void);
void graficarLineaUnitaria(float x1, float y1, float z1, 
					       float x2, float y2, float z2);

void cambiarAspectoTetera(int tecla, int x, int y);
void aplicarAnimacion(void);

/* inicia toda operación y ejecución del programa */
int main (int argc, char * argv []) {
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
	glutInitWindowPosition(350, 300);
	glutInitWindowSize(1200, 800);
	glutCreateWindow("TeteraSolidaOAlambrada");

	configurarLienzoVirtual();

	glutDisplayFunc(pintaLaObraFamosa);
	glutReshapeFunc(ejecutarRedimensionamiento);

	glutSpecialFunc(cambiarAspectoTetera);
	glutIdleFunc(aplicarAnimacion);

	glutMainLoop();
} /* fin de la función 'main' */

/* prepara el cuadro de la obra maestra: lienzo de trabajo */
void configurarLienzoVirtual(void) {
	glClearColor(0.2, 0.1, 0.1, 1.0); // activa un color para el fondo de pantalla

	GLfloat luz_difusa     [] = { 0.0, 0.4, 1.0, 1.0 };
	GLfloat luz_ambiental  [] = { 0.6, 0.8, 0.5, 0.0 };

	glEnable(GL_LIGHTING);   // agrega iluminación para los objetos (necesario para el material)
	glEnable(GL_LIGHT0);
	glEnable(GL_DEPTH_TEST); // aplica el buffer de profundidad
	glEnable(GL_NORMALIZE);  // normaliza cualquier cálculo en los materiales y en la iluminación
	glShadeModel(GL_SMOOTH); // tonos interpolares (suavidad)

	glLightfv(GL_LIGHT0, GL_DIFFUSE,  luz_difusa);
	glLightfv(GL_LIGHT0, GL_AMBIENT,  luz_ambiental);

	glLineWidth(3.5); // tamaño general para las líneas

} // fin de la función configurarLienzoVirtual 

/* ayuda a redimensionar (si hay posibilidad de cambios en la ventana) 
   e iniciar el área de proyección inicial */
void ejecutarRedimensionamiento(int anchura, int altura) {
	// comprueba que el divisor (la altura) no sea cero
	if ( altura == 0 ) altura = 1;

	glViewport(0, 0, (GLsizei) anchura, (GLsizei) altura); // define la porción para el dibujado en la pantalla

	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluPerspective(60, (GLdouble) anchura / (GLdouble) altura , 1.0, 100.0); // Perspectiva: El Mundo de la Ventana

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	gluLookAt(0.0, 0.0, 10.0, // Posición de la cámara (campo de visión del observador)
			  0.0, 0.0, 0.0,  // Lugar observable del objeto (figura tridimensional)
			  0.0, 1.0, 0.0); // dirección de vector

	GLfloat luz_posicional[] = { 1.0, 0.5, 0.5, 0.0 }; // establece una luz puntual
	glLightfv(GL_LIGHT0, GL_POSITION, luz_posicional);

} // fin de la función ejecutarRedimensionamiento

/* diseña o construye el plano cartesiano para mundos tridimensionales aplicados,
   asimismo, activa la solidez o alambrado de la tetera, según la acción proporcionada
   del usuario */
void pintaLaObraFamosa(void) {
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	/* Creación del Sistema de Coordenadas Cartesiano ante 
	   un Espacio Tridimensional (3D) */
	graficarLineaUnitaria(0.0, 8.5, 0.0, 0.0, 0.0, 0.0); // Eje Y
	graficarLineaUnitaria(9.5, 0.0, 0.0, 0.0, 0.0, 0.0); // Eje X

	/* activa y dibuja las líneas en su forma rayada */ 
	glEnable(GL_LINE_STIPPLE);
	glLineStipple(1, 0x00FF); 
	graficarLineaUnitaria(-8.6, -5.5, 0.0, 0.0, 0.0, 0.0); // Eje Z (positivo: observador)
	
	glEnable(GL_LIGHTING);

	GLfloat material_difuso   [] = { 0.5, 0.1, 1.0, 1.0 };
	GLfloat material_ambiental[] = { 0.3, 0.3, 0.2, 0.0 };
	GLfloat material_especular[] = { 1.0, 1.0, 0.5, 1.0 };

	glMaterialfv(GL_FRONT, GL_DIFFUSE, material_difuso);
	glMaterialfv(GL_FRONT, GL_AMBIENT, material_ambiental);
	glMaterialfv(GL_FRONT, GL_SPECULAR, material_especular);
	glMaterialf(GL_FRONT, GL_SHININESS, 25.0);

	glPushMatrix();
		glRotatef(angulo, 1.0, 0.0, 1.0);
		glScalef(magnitud_X, magnitud_Y, 1.0);

		if ( activarSolidez ) glutSolidTeapot(2.5);
		else				  glutWireTeapot(2.5);
	glPopMatrix();

	glDisable(GL_LINE_STIPPLE); 
	// Intercambia el buffer posterior con el anterior para forzar el dibujado
	glutSwapBuffers(); 

} // fin de la función 

/* Determina los vértices (puntos) en el espacio tridimensional
   para crear o trazar líneas */
void graficarLineaUnitaria(float x1, float y1, float z1,
						   float x2, float y2, float z2) {
	glDisable(GL_LIGHTING);

	glBegin(GL_LINES); /* dibuja y muestra la línea en la pantalla */
		glColor4f(1.0, 1.0, 1.0, 1.0);
		glVertex3f(x1, y1, z1);
		glVertex3f(x2, y2, z2);
	glEnd();

} // fin de la función graficarLineaUnitaria 

/* permite al usuario cambiar el aspecto total de la tetera clásica */
void cambiarAspectoTetera(int tecla, int x, int y) {
	// comprueba qué selección introdujó el usuario
	if ( tecla == GLUT_KEY_LEFT  ) activarSolidez = true;  // Aspecto Sólido
	if ( tecla == GLUT_KEY_RIGHT ) activarSolidez = false; // Aspecto Alambrado

	// si el usuario desea aumentar el tamaño de la figura
	if ( tecla == GLUT_KEY_UP ) {
		magnitud_X += 0.5; // incrementa su magnitud en el eje X

		if (magnitud_X >= 2.5) magnitud_X = 1.0;
	}

	// de otra manera, verifica si desea mejor disminuir su tamaño
	if ( tecla == GLUT_KEY_DOWN ) {
		magnitud_Y -= 0.5; 

		if ( magnitud_Y <= 0.0 ) magnitud_Y = 1.0;
	}


	glutPostRedisplay(); // redibuja la imagen (objeto) otra vez

} // fin de la función cambiarAspectoTetera

void aplicarAnimacion(void) {
	// Incrementa el número de grados de manera continua
	angulo += 0.2;

	// verifica si la rotación de la 
	// figura alcanzo sus 360° grados
	if ( angulo >= 360.0 ) angulo -= 360; // Aplica 'reset' y continua el proceso de animación

	glutPostRedisplay(); // no te detengas y redibujalo nuevamente

} // fin de la función aplicarAnimacion