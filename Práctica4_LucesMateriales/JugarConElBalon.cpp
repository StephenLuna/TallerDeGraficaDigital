#include <iostream>  // Biblioteca Estándar (Input/Output) de C++ (opcional)
#include <GL/glut.h> // Biblioteca Gráfica Estándar (entornos gráficos bidimensionales/tridemsionales) de OpenGL (NECESARIA)

// ::--:: Variables Constantes (datos completamente conocidos antes de la ejecución) ::--:: 
constexpr float ballRadius    = 6.5f; // define el radio del balón (magnitud)

// Valores o distancias límites (según el tamaño de la pantalla)
constexpr float xPosDerecha   =  20.0f;
constexpr float xPosIzquierda = -20.0f;
constexpr float yPosArriba    =  36.0;
constexpr float yPosAbajo	  = -2.0f;

// define e inicializa los materiales para la iluminación 
constexpr float mat_diffuse [] = { 0.0, 0.0, 0.3, 1.0 };
constexpr float mat_specular[] = { 0.5, 0.5, 0.5, 1.0 };
constexpr float mat_emission[] = { 0.5, 0.2, 0.2, 1.0 };

// --||--||-- Variables Globales (datos que serán actualizados durante la ejecución del programa) --||--||-- 

// Ubicación o punto de eje del balón previamente construido
float xPos = 0.0f;  // Coordenada X (en el origen)
float yPos = 0.0f;  // Coordenada Y (definido en el origen [0.0])

// valores de direccion
double xLeft,   xRight;
double yBottom, yTop;    

// define e inicializa valor determinado 
// para la velocidad de movimiento que obtendrá el balón
float xSpeed = 0.01f; // en eje X
float ySpeed = -.15f; // en eje Y

/* -- Diseño Abstracto para el Mecanismo del Modelo y objeto gráfico (FUNCIONES) -- */

/*
	[1]. Construcción (estructura) de la superficie (suelo)
*/
void setup(void);
void drawScene(void);
void resize(int w, int h);
void keyInput(unsigned char key, int x, int y);
/*
	[2]. Estructura General del Balón (el objeto que estará dentro de la escena arquitectónica)
*/
void iluminacion(void);
void showTheBall(void);
void animarBalon(void);
void timeON(void);

/* Inicia la ejecución del programa (aplicación OpenGL) 
   [just like the ON button from T.V.] */
int main(int argc, char* argv[]) {
	/* inicia el gestor de ventana (pantalla digital) y equipamiento del TOOLKIT GLUT */
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
	glutInitWindowPosition(55, 55);
	glutInitWindowSize(500, 550);
	glutCreateWindow("CanYouPassTheBall?");

	setup(); // list@s... cámara y acción...!

	glutDisplayFunc(drawScene);
	glutReshapeFunc(resize);
	
	glutKeyboardFunc(keyInput);
	glutIdleFunc(timeON);

	// aplica ciclo infinito de eventos para mantener activa la pantalla, 
	// así como sus efectos gráficos (movimiento del balón)
	glutMainLoop(); 

} /* fin de la función 'main' */

// ===== Implementación Real al Diseño de Funciones (comportamientos específicos para la aplicación) ===== 

/********************************************************************
		  MECANISMOS PARA LA ESCENA ARQUITECTONICA: "El Suelo"
*********************************************************************/

/* prepara las herramientas artisticas 
   antes de esculpir la obra completa [i.e. iluminación y materia] */
void setup(void) {
	glClearColor(0.1, 0.3, 0.5, 0.0);

	// Activa los estados del "Pipeline" de OpenGL
	glEnable(GL_DEPTH_TEST);	 // Buffer de profundidad (Z-Buffering)
	glEnable(GL_LIGHTING);		 // la luz artificial (simulación del sol)
	glEnable(GL_COLOR_MATERIAL); // indica a OpenGL que mantenga los colores establecidos para las primitivas
	glEnable(GL_LIGHT0);		 // 'Enciende' la primera luz (nivel de iluminación: baja)
	glEnable(GL_CULL_FACE);

	// define e inicializa los valores 
	// (en formato RGBA) para las luces (iluminación del objeto)
	float lightAmb[]	    = { 0.0, 0.0, 0.0, 1.0 }; // Ambiental
	float lightDifAndSpec[] = { 1.0, 1.0, 1.0, 1.0 }; // Difuso y Especular
	float lightPos[]	    = { 0.5, 0.5, 0.2, 1.0 }; // La posición de la luz artificial
	float globAmb[]			= { 0.2, 0.2, 0.3, 1.0 }; // Ambiental (global)

	// el material que será hecho el "suelo"
	float matSpec[] = { 1.0, 1.0, 1.0, 1.0 }; 

	// agrega las propiedades necesarias para ofrece la simulación "real" de la luz 
	glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmb);
	glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDifAndSpec);
	glLightfv(GL_LIGHT0, GL_SPECULAR, lightDifAndSpec);
	glLightfv(GL_LIGHT0, GL_POSITION, lightPos);

	glLightModelfv(GL_LIGHT_MODEL_AMBIENT, globAmb); // Ambiente global

	// agrega toda propiedad específica para crear el material de la figura
	glMaterialfv(GL_FRONT, GL_SPECULAR, matSpec);
	glMaterialf(GL_FRONT, GL_SHININESS, 30);

	// activa el color del material, según los parámetros definidos posteriormente
	glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE); 

	glShadeModel(GL_FLAT); // indica a OpenGL permanecer en colores más altos y brillosos (objetos más duros)
	glCullFace(GL_BACK);

} // fin de la función setup

/* ya que las herramientas del artista es ya especificada,
   puede ahora pintar (construir) su obra [i.e. el suelo en general] */
void drawScene(void) {
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glEnable(GL_DEPTH_TEST);

	// antes... asegura que la lente de la cámara sea el Frustum (3D)
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	glFrustum(-5.0, 5.0, -5.0, 5.0, 5.0, 100.0);

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	int i = 0;

	gluLookAt(0.0, 5.0, 30.0, 0.0, 10.0, 0.0, 0.0, 1.0, 0.0);

	for ( float z = 100.0; z > -100; z -= 5.0 ) {
		/* Creación de líneas rayadas gruesas */
		glBegin(GL_TRIANGLE_FAN);
			for ( float x = -100.0; x < 100.0; x += 4.2 ) {
				if ( i % 2 ) glColor4f(0.2, 0.3, 0.5, 1.0);
				else	     glColor4f(1.0, 1.0, 1.0, 0.0);

				glNormal3f(0.2, 0.5, 0.65);

				glVertex3f(x, 0.0, z - 5.0);
				glVertex3f(x, 0.0, z);

				++i;
			}
		glEnd();

		++i;
	} // fin del bucle for (EXTERNO)

	showTheBall(); 

	glutSwapBuffers();

} // fin de la función drawScene

/* determina la dimensión de la ventana cuando 
   el usuario desea modificar su tamaño original */  // <--- MODIFICAR AQUÍ
void resize(int w, int h) {
	if ( h == 0 ) h = 1;

	GLfloat aspecto = (GLfloat)w / h;

	glViewport(0, 0, w, h); // ajusta el lienzo universal (porción de dibujado)

	// verifica y define la magnitud del área proyectada 
	// (cálculos matemáticos necesarios)
	if ( w <= h ) {
		xLeft  = -1.0;
		xRight =  1.0;

		yBottom = -1.0 / aspecto;
		yTop    =  1.0 / aspecto;
	}
	else {
		xLeft  = -1.0 * aspecto;
		xRight =  1.0 * aspecto;

		yBottom = -1.0;
		yTop    =  1.0;
	}

} // fin de la función resize

/* permite al usuario salir de la aplicación (pantalla dibujada) */
void keyInput(unsigned char key, int x, int y) {
	if ( key == 27 ) exit(0);
} // fin de la función keyInput

/************************************************************************
				EL COMPORTAMIENTO REAL DEL "BALÓN"
*************************************************************************/

/* activa el color (material) de iluminación del objeto */
void iluminacion(void) {
	float light_position[] = { -1.0, 1.0, -3.0, 0.0 }; // posición de la luz reflejada.

	glMaterialfv(GL_FRONT, GL_DIFFUSE,  mat_diffuse);
	glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
	glMaterialf(GL_FRONT,  GL_SHININESS, 50);
	glMaterialfv(GL_FRONT, GL_EMISSION, mat_emission);

	glLightfv(GL_LIGHT0, GL_POSITION, light_position);

} // fin de la función iluminación

/* dibuja y muestra en la pantalla (ventana del usuario) el movimiento 
   dinámico (animación en general) del balón sobre la superficie anteriormente 
   construida (i.e. la escena arquitectónica) */
void showTheBall(void) {
	/*
		Ya que es posible que las luces y materiales, anteriormente definidas para la superficie (escena del suelo),
		pueden interferir o coincidir con la esfera... obliga a OpenGL guardar estas nuevas luces (estado absoluto)
		como también los colores actuales antes de que la esfera pueda teñirlos todos
	*/
	glPushAttrib(GL_LIGHTING_BIT | GL_CURRENT_BIT | GL_DEPTH_BUFFER_BIT);
		glDisable(GL_DEPTH_TEST); // desactiva para evitar parpadeos con el balón bidimensional

		// prepara y configura la posición de la luz 
		// y su material (para el balón dibujado)
		iluminacion();

		glPushMatrix();
			// mueve (traslada) el balón a ejes (coordenadas cartesianas) determinadas
			glTranslatef(xPos, yPos, 0.0);//5.0f); 

			/* construcción del balón y color de relleno: Rojo */
			glColor4f(1.0, 0.0, 0.0, 1.0); 
			glutSolidSphere(ballRadius, 50, 50);

		glPopMatrix();
	/*
		devuelve la máquina de estados de OpenGL tal como estaba 
		(regresa la pureza o estado original del suelo)
	*/
	glPopAttrib(); 

} // fin de la función showTheBall

/* calcula y procesa puntos de movimiento continuos para ofrecer 
   una simulación casi "real" al rebote del balón previamente construido */
void animarBalon(void) {
	// aplica las unidades por frame (fotogramas) 
	// para generar la animación correcta
	xPos += xSpeed;
	yPos += ySpeed;

	// verifica los límites para las coordenadas en eje X
	if ( xPos > xPosDerecha ) {
		xPos   = xPosDerecha;
		xSpeed = -fabs(xSpeed);
	}
	else 
		if ( xPos < xPosIzquierda ) {
			xPos   = xPosIzquierda;
			xSpeed = fabs(xSpeed);
		}

	// ahora comprueba los límites válidos para la coordenada en eje Y
	if ( yPos > yPosArriba ) {
		yPos   = yPosArriba;
		ySpeed = -fabs(ySpeed);
	}
	else 
		if ( yPos < yPosAbajo ) {
			yPos   = yPosAbajo;
			ySpeed = fabs(ySpeed);
		}

} // fin de la función animarBalon

/* determina cuál es el lapso para cada rebote o movimiento concreto
   que puede realizar dicho balón */
void timeON(void) {
	// actualiza el movimiento (rebote) del balón, según su posición localizada
	animarBalon(); 

	glutPostRedisplay();
} // fin de la función timeON