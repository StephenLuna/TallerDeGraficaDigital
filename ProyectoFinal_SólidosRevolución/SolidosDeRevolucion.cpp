/*
    A continuación, se da el diseño general del código (aplicación OpenGL) para construir o 
    formar sólidos de revolución mediante técnicas matemáticas sutiles y eficientes (para este
    proyecto, cuatro de ellos, que dependera muchísimo con alguna función algébraica determinada).

    Integrantes:
                 [1]. Stephen Luna Ramírez.
                 [2]. Ana Sofía Rangel Paredes.
                 [3]. Maximiliano Álvarez Álvarez.
                 [4]. Alejandro Martínez Cortés.
*/

#ifdef _WIN32 // comprueba si el usuario está ante un entorno o S.O. Windows
    #include <Windows.h> // si es así, agrega la biblioteca exclusiva para tal sistema (para nuestro caso, la limpieza de pantalla)
#endif // _WIN32 

#include <iostream> // Biblioteca Estándar (Entrada/Salida) de C++ 
#include <thread>   /* Biblioteca para la gestión de subprocesos (cada uno de ellos, posee un ID único). 
                       Ésta misma sirve para intercambiar estados, unid y/o desprender hilos [usados en la concurrencia del hardware] */

#include <chrono>   // Biblioteca que permite medir, representar y manipular correcta y eficientemente cualquier intervalo de tiempo y puntos temporales más precisos
#include <string>   // Biblioteca que proporciona formas modernas y seguras al manejar cualquier dato string (cadena de caracteres) [i.e. métodos esenciales para la manipulación de cadenas] 
#include <limits>

#include <math.h>    // Biblioteca Estándar de C que facilita la realización (procedimientos mecánicos) de una gran cantidad de cálculos matemáticos 
#include <GL/glut.h> // Biblioteca Gráfica Estándar (NECESARIA) de OpenGL (manipulación de gráficos bidimensionales o tridimensionales)

using namespace std;

/* == Variables Constantes (datos que no requieren modificación 
   durante la ejecución del programa) == */
constexpr double PI                = 3.1416;
constexpr int    NUM_SUBINTERVALOS = 50;
constexpr int    PORCIONES         = 40;
constexpr short  VALORES_RGBA      = 4;

/* --- Variables Globales (información actualizable y vista por todo el código) --- */

// Propiedades de Iluminación (efectos de luces artificiales [configuración inicialmente en cero])
GLfloat luz_posicion  [VALORES_RGBA] = { 0.0f };
GLfloat luz_ambiental [VALORES_RGBA] = { 0.0f };
GLfloat luz_difusa    [VALORES_RGBA] = { 0.0f };
GLfloat luz_especular [VALORES_RGBA] = { 0.0f };

// Propiedades Necesarias para la definición de Material (efecto realístico) [configuración inicialmente en cero]
GLfloat material_difusa    [VALORES_RGBA] = { 0.0f };
GLfloat material_especular [VALORES_RGBA] = { 0.0f };
GLfloat material_emission  [VALORES_RGBA] = { 0.0f };
GLfloat material_ambiental [VALORES_RGBA] = { 0.0f };

// define (aplica 'reset') color negro para deshabilitar emisiones 
// e intensidades especulares para ciertos sólidos de revolución
GLfloat no_emission        [VALORES_RGBA] = { 0.0f, 0.0f, 0.0f, 1.0f };
GLfloat no_specular        [VALORES_RGBA] = { 0.0f, 0.0f, 0.0f, 1.0f };

// corresponde la intensidad de brillo para dicho material
GLfloat nivel_reflectancia = 0.0f; 

// Límites de Integración (dado una función f(x), se evaluan a partir de (x = a) y (x = b))
float a = 0.0f;            // inicialmente en cero
float b = 0.0f;            // inicialmente en cero
short funcion_elegida = 0; // representa la función matemática actual a resolver (y graficar)

// Interacción aplicando transformación gráfica de rotación
float rotar_ejeX =  45.0f;
float rotar_ejeY = -45.0f;
// Interacción mediante transformación gráfica de traslación (aleja o acerca la cámara hacia el objeto dado)
float zoom = -10.0f;
// aplica transformación gráfica (escalamiento) para determinar el tamaño deseado del cuerpo sólido
float alterar_dimension_EjeX   = 1.0f;
float alterar_dimension_EjeY   = 1.0f;

// ** Valores Lógicos (notifica a la máquina cuándo es necesario cambiar de estado 
// [de tal manera que al aplicar diferentes técnicas o mecanismos, permita modificar los 
// escenarios específicos que debe responder la aplicación]) **
bool ventana_OpenGL_activa    = false;
bool modo_representacion_wire = false;
bool esActivadoDimensionEjeX  = false;
bool activarSombreadoFLAT     = false;

/** >>> Diseño Abstracto (Estructura General) de Mecanismos (Funciones) de la Aplicación >>> **/
double calcularVolumenSolido();
double f(double x);

void configurar_propiedades_opticas();
void aplicarLucesYMaterialEsfera();
void establecer_iluminacion_restante();

void definirParametros_cristalAsimetrico();
void establecerMaterial_cartonCono();
void aplicarPropiedadesMetalicas_cilindro();

void graficarElSolidoDeRevolucion();

void reshape(int w, int h);
void display(void);

void interaccion_usuario(int tecla, int x, int y);
void interpretar_comandoTeclado(unsigned char tecla, int x, int y);
void procesar_entradaMouse(int boton, int estado, int x, int y);

void desplegar_guia_usuario();
void exponer_opcionesGeometricas();
void mostrar_manual_de_usuario();

void limpiar_pantalla();
void desplegarModoApagar();

// arranque inicial y primordial para la ejecución del programa
int main (int argc, char * argv[]) {
    desplegar_guia_usuario();
    ventana_OpenGL_activa = true;
    
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
    glutInitWindowPosition(45, 55);
    glutInitWindowSize(1200, 850);
    glutCreateWindow("FourRevolutionsSolids");

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);

    glutSpecialFunc(interaccion_usuario);
    glutKeyboardFunc(interpretar_comandoTeclado);
    glutMouseFunc(procesar_entradaMouse);

    glutMainLoop();
} /* fin de la función 'main' */

/* ===:::=== Implementación Real de las Funciones/Comportamientos del Programa ===:::=== */

/* determina el volumen del sólido aproximado,
   aplicando la fórmula o regla del Trapecio */
double calcularVolumenSolido() {
    double h = ( b - a ) / NUM_SUBINTERVALOS;
    double suma = 0.0;
    double x, y;

    y = f(a); // calcula la función f(x) en el intervalo a = -2
    suma += 0.5 * ( y * y );
    
    // Dado al número de particiones ((n) subintervalos)
    for ( int n = 1; n < NUM_SUBINTERVALOS; ++n ) {
        x = a + ( n * h );
        y = f(x);

        suma += y * y; // genera la suma, según la fórmula aplicada
    }

    y = f(b); // calcula, finalmente, la función f(x) en el intervalo b = 2
    suma += 0.5 * ( y * y );

    return ( PI * suma * h );

} // fin de la función calcularVolumenSolido

/* aplica (resuelve) la función f(x) para generar 
   un sólido de revolución concreto proporcionado en 
   la documentación (véase el archivo .pdf adjunto) */
double f(double x) {
    double volumen_solido = 0.0;
    
    // Verifica si la función introducida por el usuario corresponde a la esfera
    if ( funcion_elegida == 0 ) {
        /* 
            ya que es posible, que al calcular el volumen de sólido
            mediante la aplicación de la regla de trapecio, podría
            generar errores muy pequeños... calculamos primero la operación matemática
        */
        volumen_solido = 4.0 - (x * x);

        // comprueba que sea un número positivo y no nulo (vacío)
        return (volumen_solido > 0.0 ? sqrt(volumen_solido) : 0.0);
    }
    // De lo contrario:
    
    // es posible que sea un "cono truncado"
    if ( funcion_elegida == 1 ) volumen_solido = x + 1;
    // o bien, puede ser "la gota de agua" (lágrima asimétrica)
    if ( funcion_elegida == 2 ) volumen_solido = x * sqrt(2 - x);
    // si no es ninguno, entonces, debe ser el "cilindro"
    if ( funcion_elegida == 3 ) volumen_solido = 2;      // es decir, f(x) = 2

    return volumen_solido;

} // fin de la función f

/* aplica los efectos de iluminación y material para el objeto 
   sólido a construir(transformar) */ 
void configurar_propiedades_opticas() {
    glEnable(GL_DEPTH_TEST); 
    glEnable(GL_NORMALIZE);  // normaliza cualquier cálculo en los materiales y en la iluminación
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0); 

    if ( funcion_elegida == 0 ) {
        aplicarLucesYMaterialEsfera();
        nivel_reflectancia = 35.0f;

        //glEnable(GL_COLOR_MATERIAL);
    }
    else {
        establecer_iluminacion_restante();
        glDisable(GL_COLOR_MATERIAL);
    }

    if ( funcion_elegida == 1 ) establecerMaterial_cartonCono();
    if ( funcion_elegida == 2 ) definirParametros_cristalAsimetrico();
    if ( funcion_elegida == 3 ) aplicarPropiedadesMetalicas_cilindro();

    glLightfv(GL_LIGHT0, GL_POSITION, luz_posicion);
    glLightfv(GL_LIGHT0, GL_AMBIENT,  luz_ambiental);
    glLightfv(GL_LIGHT0, GL_DIFFUSE,  luz_difusa);

    if (funcion_elegida != 0) glLightfv(GL_LIGHT0, GL_SPECULAR, luz_especular);
    else                      glLightfv(GL_LIGHT0, GL_SPECULAR, no_specular); // desactiva la luz especular solamente para la esfera

    glMaterialfv(GL_FRONT, GL_SPECULAR, material_especular);
    glMaterialfv(GL_FRONT, GL_DIFFUSE,  material_difusa);

    if ( funcion_elegida == 0 ) glMaterialfv(GL_FRONT, GL_EMISSION, material_emission);
    else                        glMaterialfv(GL_FRONT, GL_EMISSION, no_emission); // desactiva la emisión para el resto de los sólidos a construir

    glMaterialfv(GL_FRONT, GL_AMBIENT,  material_ambiental);
    glMaterialf(GL_FRONT, GL_SHININESS, nivel_reflectancia);

    if ( activarSombreadoFLAT ) glShadeModel(GL_FLAT);
    else                        glShadeModel(GL_SMOOTH);

} // fin de la función aplicarIluminacion

/* con las herramientas ya dadas (las bases) es posible ahora 
   dibujar (generar) los sólidos de revolución cuyos cuerpos 
   tridimensionales son la nueva generación de figuras u objetos gráficos */
void display(void) {
    if ( modo_representacion_wire ) glClearColor(0.0f, 0.0f, 0.1f, 1.0f); // azul fuerte
    else                            glClearColor(0.45f, 0.15f, 0.22f, 1.0f); // Vino tinto (en tono más o menos elegante)

    // Limpia cualquier buffer que podría contener la aplicación: buffer de profunidad y color
    // esto es, limpia continuamente la pantalla para generar los gráficos necesarios (i.e. el sólido de revolución
    // y movimientos realizados por el usuario mismo)
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity(); // carga la matriz de identidad (el objeto, generalmente)

    /* aplica las transformaciones gráficas necesarias
       para el movimiento dinámico del sólido (a través
       de la interacción del usuario) */
    glTranslatef(0.0f, 0.0f, zoom);

    glRotatef(rotar_ejeX, 1.0f, 0.0f, 0.0f);
    glRotatef(rotar_ejeY, 0.0f, 1.0f, 0.0f);
    glScalef(alterar_dimension_EjeX, alterar_dimension_EjeY, 1.0f);

    glTranslatef(( -( a + b ) * 0.5 ), 0.0f, 0.0f);

    configurar_propiedades_opticas();
    graficarElSolidoDeRevolucion();

    glutSwapBuffers();

} // fin de la función display

/* determina la configuración de la ventana
   en el caso de existir posibles cambios (redimensiones),
   asimismo, iniciar el área de proyección de la pantalla */
void reshape(int w, int h) {
    if ( h == 0 ) h = 1;

    double aspecto = (double)w / (double)h;

    // determina la porción que puede ser utilizada para el dibujo
    glViewport(0, 0, w, h);      
    // aplica la transformación de proyección (la manera de visualizar la escena)
    glMatrixMode(GL_PROJECTION); 
    glLoadIdentity(); 

    // tipo de proyección: perspectiva (reduce y estira los objetos 
    // (campo de visión meramente tridimensional))
    gluPerspective(45.0, aspecto, 1.0, 300.0); 
    // aplica la transformación de modelado (necesaria para emitir 
    // transformaciones gráficas [traslación, rotación, escalamiento])
    glMatrixMode(GL_MODELVIEW);                

} // fin de la función reshape

/* mediante la fórmula o técnica matemática aplicada, genera 
   el cuerpo sólido deseado, según la función matemática [generalmente, 
   ecuaciones de primer y segundo grado] y límites de intregración */
void graficarElSolidoDeRevolucion() {
    double dx     = ( b - a ) / NUM_SUBINTERVALOS;
    double dTheta = ( 2.0 * PI ) / PORCIONES;

    // verifica si es necesario o no activar la 
    // representación alambrica (estado wire) del sólido
    if ( modo_representacion_wire ) {
        glDisable(GL_LIGHTING); // si es así, desactiva (apaga) las luces para contemplarlo
        glLineWidth(1.21);      // agrega un poco de grosor a las líneas
        glBegin(GL_LINE_STRIP); // ahora, construye estas líneas, pero en pares (parejas) y no separadas
    }
    else { // de otra manera...
        glEnable(GL_LIGHTING);    // habilita (enciende) las luces para ofrecer tonalidades y materiales precisos al sólido
        glBegin(GL_TRIANGLE_FAN); // realiza todo fragmento (la aplicación al volumen de sólidos de revolución) mediante figuras triangulares (estilo abánico)
    }
        for ( int n = 0; n < NUM_SUBINTERVALOS; ++n ) { // comienza dividir (fragmentar estas piezas (curvas pequeñas)) para formar la figura (el cuerpo sólido)
            double x1 = a + ( n * dx );
            double x2 = x1 + dx;

            double r1 = f(x1);
            double r2 = f(x2);

            for ( int fragmento = 0; fragmento < PORCIONES; ++fragmento ) { // para cada porción, realiza/determina
                double th1 = fragmento * dTheta;
                double th2 = th1 + dTheta;

                double v00x = r1 * cos(th1); double v00z = r1 * sin(th1);
                double v01x = r1 * cos(th2); double v01z = r1 * sin(th2);
                double v11x = r2 * cos(th2); double v11z = r2 * sin(th2);
                double v10x = r2 * cos(th1); double v10z = r2 * sin(th1);

                glNormal3f(0.0f, cos(th1), sin(th1));

                glVertex3f(x1, v00x, v00z); glVertex3f(x1, v01x, v01z);
                glVertex3f(x2, v11x, v11z); glVertex3f(x2, v10x, v10z);

            }

        }
    glEnd();

} // fin de la función graficarElSolidoDeRevolucion

/* Verifica el sistema operativo en ejecución (Linux/MacOS o Windows) 
   con el fin de aplicar el método correcto para limpiar la terminal.

    Esto garantiza que la función de limpieza sea compatible y consistente
    en diferentes entornos */
void limpiar_pantalla() {
    #ifdef _WIN32
        system("cls");   // Ambiente Windows
    #else
        system("clear"); // Ambiente UNIX
    #endif // _WIN32

} // fin de la función limpiar_pantalla


/* indica al usuario las posibles opciones e interacciones que puede 
   ingresar y hacer con la aplicación, una vez introducido dicha entrada */ // HACER EL MANEJO DE EXCEPCIONES
void desplegar_guia_usuario() {
    string respuesta_del_usuario;

    cout << "Iniciando ";

    for ( short punto_suspensivo = 1; punto_suspensivo <= 3; ++punto_suspensivo ) {
        this_thread::sleep_for(chrono::seconds(1)); // pausa breve para el impreso del dato (1 segundo)
        cout << '.';
    }

    limpiar_pantalla();

    cout << "\n\t\tTe Ofrezco mis Cuatro Flores en **Sólidos de Revolución**\n\n";

    cout << "Partiendo de la posibilidad de transformar cualquier ecuación algebraica —siempre que se definan\n"
         << "los límites de integración— en un sólido determinado, mediante técnicas matemáticas como la\n"
         << "integración y fórmulas exactas para el cálculo de volumen, puede obtenerse su volumen preciso y\n"
         << "aproximarse numéricamente mediante la discretización del dominio en (n) subintervalos, es decir,\n"
         << "pequeños fragmentos de las curvas que definen la región. Estos subintervalos permiten construir\n"
         << "la geometría, el tamaño y la orientación del objeto en un entorno gráfico tridimensional.\n\n"

         << "A continuación, se solicita al usuario que seleccione una configuración predefinida para generar un\n"
         << "sólido de revolución concreto; la tabla correspondiente se mostrará en la terminal una vez que el\n"
         << "usuario haya leído los términos anteriores.\n\n\n";

    cout << "¿Desea comenzar o rechazar la operación? [Responda \"si\" (caso afirmativo) o \"no\" (caso de cancelación)]\n>> ";

    // repite mientras la entrada del usuario no sea válido
    while ( true ) {
        // intenta examinar si el dato introducido es correcto 
        // [i.e. si es una cadena de caracteres o existe un problema en el flujo]
        if ( cin >> respuesta_del_usuario ) {
            // limpia cualquier dato "basura", incluyendo el salto de línea 
            // que hubiera podido quedar en el buffer
            cin.ignore((numeric_limits<streamsize>::max)(), '\n');

            // Para cada caracter de la cadena (string), convierte y almacena su letra en mayúscula
            for ( short letra = 0; letra < respuesta_del_usuario.length(); ++letra ) {
                respuesta_del_usuario[letra] = toupper(respuesta_del_usuario[letra]);
            }

            // ahora verifica que la entrada del usuario sea exactamente lo que se le pide
            if ( respuesta_del_usuario == "SI" || respuesta_del_usuario == "NO" ) {
                // si es así, finaliza el ciclo de verificación para seguir con 
                // las demás instrucciones del programa
                break; 
            } 
            else { // de otra manera
                cout << "\nADVERTENCIA: ha intentado introducir un dato no válido (desconocido -- [ " << respuesta_del_usuario << " ])\n";
                cout << "\nPedimos, por favor, intentarlo de nuevo: ¿Desea iniciar o finalizar la aplicación? [RESPONDER (si/no)]: ";
            }
        }
        else { // de lo contrario
            cin.clear();         // limpia la entrada que no es válida o correcta para la ejecución del programa
            cin.ignore(( numeric_limits<streamsize>::max )(), '\n');

            cout << "\nERROR al leer los datos. Inténtelo nuevamente.\n\n>> ";

        }
    }

    if ( respuesta_del_usuario == "NO" ) { // si la respuesta fue "salir" del programa
        limpiar_pantalla();
        desplegarModoApagar();

        exit(0); // cierra, entonces, toda la aplicación
    }
    
    this_thread::sleep_for(chrono::milliseconds(110)); // espera lacónicamente antes de limpiar pantalla
    limpiar_pantalla();

    exponer_opcionesGeometricas();

} // fin de la función desplegar_guia_usuario

/* simple función que muestra la finalización del programa
   cuando el usuario desea salir */
void desplegarModoApagar() {
    string salir_del_programa = "FINALIZANDO...";

    for ( short letra = 0; letra < salir_del_programa.length(); ++letra ) {
        cout << salir_del_programa[letra];
        this_thread::sleep_for(chrono::milliseconds(450));
    }

    limpiar_pantalla();

} // fin de la función desplegarModoApagar

/* muestra al usuario las opciones disponibles que puede seleccionar ante la creación de un cuerpo sólido,
   aplicado mediante los sólidos de revolución (para este caso, cuatro diferentes) */
void exponer_opcionesGeometricas() {
    cout << "\nMuy bien. Avancemos al siguiente peldaño. Por favor, examine con atención la tabla que se\n"
         << "mostrará a continuación:\n\n";
    
    printf("==================================================================================================================================\n");
    printf("%-30s || %-30s || %-30s || %-35s\n", "Configuración / Opción", "Sólidos de Revolución", 
           "Volumen del Sólido", "Expresión Matemática de la curva");
    printf("-----------------------------++-----------------------------++-----------------------------++-------------------------------------\n");
    
    printf("%-28d || %-29s || %-29s || %-29s\n", 0, "Esfera Clásica", "32π/3 u^3", "f(x) = sqrt(4 - x^2)");
    printf("%-28d || %-28s || %-29s || %-29s\n", 1, "Cono Truncado", "12π u^3", "f(x) = x + 1");
    printf("%-28d || %-28s || %-29s || %-29s\n", 2, "La Gota de Agua", "4π/3 u^3", "f(x) = x * sqrt(2 - x)");
    printf("%-28d || %-28s || %-29s || %-29s\n", 3, "Cilindro", "16π u^3", "f(x) = 2");
    printf("==================================================================================================================================\n");

    cout << "\nConsiderando las opciones disponibles para la construcción de cuerpos sólidos mediante sólidos\n"
         << "de revolución, se solicita al usuario que introduzca una de las alternativas propuestas, respetando\n"
         << "las características y el formato establecidos en la tabla.\n\n";

    cout << "NOTA IMPORTANTE: para acceder al **manual de uso** y a las **instrucciones de interacción** con la aplicación,\n"
         << "presione la tecla u opción [4].\n\n";

    cout << "¿Qué Sólido de Revolución desea construir? [Ej: {2}]\n >> ";
    
    // repite mientras los datos no sean consistentes o no válidos
    while ( true ) {
        // examina si la entrada del usuario es el tipo de dato esperado
        if ( cin >> funcion_elegida ) {
            cin.ignore(( numeric_limits<streamsize>::max )(), '\n');

            // si la entrada no cumple con los criterios dados por el programa
            if ( funcion_elegida < 0 || funcion_elegida > 4 ) {
                cout << "\n\nError: El dato introducido >> " << funcion_elegida << " << no pertenece ninguna de las opciones solicitadas.\n"
                     << "\nPor favor, intente introducir nuevamente una opción de la tabla mostrada [Ejemplo: {1}]: ";
                continue;
            }

            break;
        }
        else {
            cout << "\n\nADVERTENCIA: el dato introducido **no es válido**.\n"
                 << "\nLea cuidadosamente e intente introducir una opción disponible en la tabla mostrada.\n"
                 << "[ Ejemplo: para seleccionar la esfera introduzca '0' ]\n\n\t>> ";

            cin.clear();
            cin.ignore((numeric_limits<streamsize>::max)(), '\n');
        }
    }

    // establece los límites de integración, según el sólido de revolución ingresado
    switch ( funcion_elegida ) {
        case 0: a = -2.0f; b = 2.0f; // esfera
            break;  
        case 1: a = 0.0f; b = 3.0f;  // cono truncado
            break;
        case 2: a = 0.0f; b = 2.0f;  // gota de agua
            break;
        case 3: a = 0.0f; b = 4.0f;  // cilindro
            break;
        case 4: mostrar_manual_de_usuario();
            break;
    }
    
    this_thread::sleep_for(chrono::milliseconds(120)); // espera un poco antes borrar cualquier dato impreso en la terminal del usuario
    limpiar_pantalla();

} // fin de la función exponer_opcionesGeometricas

/* imprime las instrucciones que puede recibir la máquina por parte del usuario,
   es decir, menciona qué posibles acciones puede realizar el usuario ante el sólido de revolución */
void mostrar_manual_de_usuario() {
    limpiar_pantalla();

    cout << "\n\t\t\t\t\t::---:: Manual de Uso ::---::\n\n";

    cout << "A continuación se presenta, de forma concisa, el procedimiento correcto para la visualización\n"
         << "digital de un sólido de revolución concreto. Tras la lectura atenta de las instrucciones, se solicitará\n"
         << "confirmación de que está listo para continuar; una vez aceptada, la interfaz volverá\n"
         << "inmediatamente a la tabla previamente mostrada [si aún no ha iniciado la ventana gráfica a mostrar].\n"
         << "Se recomienda leer las indicaciones con detenimiento antes de confirmar.\n\n\n";

    printf("%-40s || %-32s || %-30s || %-32s\n", "Teclado / Atajos de teclado", "Función / Acción (teclado)",
        "Ratón / Controles del mouse", "Función / Acción (mouse)");
    printf("-----------------------------------------++--------------------------------++-------------------------------++--------------------------------\n");

    printf("%-40s %-40s %-30s %-32s\n", "←", "Rotar Sólido (lado izquierdo)", "Botón Derecho", "Aumentar la magnitud del Sólido");
    printf("%-40s %-40s %-30s %-32s\n", "→", "Rotar Sólido (lado derecho)", "Botón Izquierdo", "Reducir la magnitud del Sólido");
    printf("%-40s %-32s %-30s %-32s\n", "↑", "Rotar Sólido hacia arriba", "", "");
    printf("%-40s %-32s %-30s %-32s\n", "↓", "Rotar Sólido hacia abajo", "", "");
    printf("%-38s %-32s %-30s %-32s\n", "[+]", "Zoom (acercar objeto de la cámara)", "", "");
    printf("%-38s %-32s %-30s %-32s\n", "[-]", "Zoom (alejar objeto de la cámara)", "", "");
    printf("%-38s %-32s %-30s %-32s\n", "[A]", "Convertir objeto estado Alambrado", "", "");
    printf("%-38s %-32s %-30s %-32s\n", "[S]", "Convertir objeto estado Sólido", "", "");
    printf("%-38s %-32s %-30s %-32s\n", "[X]", "Aumentar/Reducir dimensión en eje X [utilizar ratón]", "", "");
    printf("%-38s %-32s %-30s %-32s\n", "[Y]", "Aumentar/Reducir dimensión en eje Y [utilizar ratón]", "", "");
    printf("%-38s %-32s %-30s %-32s\n", "[F]", "Suavizar tonos e intensidades para un sólido concreto [aplicación de sombras (opción por defecto)]", "", "");
    printf("%-38s %-32s %-30s %-32s\n", "[T]", "Aplicar tonos más brillosos y tonalidades (sombreado) más planas", "", "");
    printf("%-38s %-32s %-30s %-32s\n", "[SPACE]", "Mostrar Manual de Uso", "", "");
    printf("%-38s %-32s %-30s %-32s\n", "[ENTER]", "Mostrar Tabla de Opciones", "", "");

    cout << "\nNOTA: puede consultar en cualquier momento esta guía y la tabla para la selección de un 'sólido de revolución'.\n"
         << "En la ventana del sólido dibujado, utilice las siguientes teclas: **Consultar tabla previa** —\n"
         << "[ENTER]; **Consultar guía instructiva** — [SPACE] (barra de espacio).\n\n";

    if ( !ventana_OpenGL_activa ) { // verifica si la ventana gráfica es ya activada (i.e. ¿el sólido de revolución es ya dibujado?)
        char entrada_del_usuario;
        // de no ser así, entonces, significa que el usuario sigue aún en la terminal de su computadora
        cout << "Para continuar, ingrese la tecla [s]\n>> "; 

        // repite mientras no sea válido la entrada del usuario
        while ( true ) {
            // verifica si el tipo de dato introducido es el esperado
            if ( cin >> entrada_del_usuario ) {
                cin.ignore(( numeric_limits<streamsize>::max )(), '\n');

                // si el dato no cumple con los estándares de la aplicación
                if ( ( entrada_del_usuario != 's' ) && ( entrada_del_usuario != 'S' ) ) {
                    cout << "\n\nError: ha intentado introducir un dato no correcto >> " << entrada_del_usuario << " <<.\n"
                         << "\nPor favor, ingrese nuevamente la tecla [s] para continuar: "; 
                    continue; // continua hasta que la entrada del usuario sea totalmente correcto
                }
                // de otra manera
                break; // finaliza el ciclo de verificación y prosigue
            }
            else { // de lo contrario, existe errores en el flujo de datos procesados
                cout << "\n\nADVERTENCIA: no fue posible aceptar la entrada por carecer de criterios solicitados.\n"
                     << "\nPedimos que ingrese nuevamente aquí la tecla [s] para continuar >> ";

                cin.clear();
                cin.ignore((numeric_limits<streamsize>::max)(), '\n');
            }
        }
        
        this_thread::sleep_for(chrono::milliseconds(150));
        limpiar_pantalla();
        
        exponer_opcionesGeometricas(); // por tanto, regresa a la página anterior (i.e. la tabla para seleccionar una opción disponible)
    }
 
} // fin de la función mostrar_manual_de_usuario

/* permite al usuario poder interactuar (realizar eventos específicos mediante teclado)
   con la pantalla o entorno absolutamente gráfico (i.e. rotar el sólido generado) */
void interaccion_usuario(int tecla, int x, int y) {
    if ( tecla == GLUT_KEY_RIGHT ) rotar_ejeY += 5.2;
    if ( tecla == GLUT_KEY_LEFT  ) rotar_ejeY -= 5.2;

    if ( tecla == GLUT_KEY_UP   ) rotar_ejeX += 5.2;
    if ( tecla == GLUT_KEY_DOWN ) rotar_ejeX -= 5.2;

    glutPostRedisplay(); // redibujalo nuevamente

} // fin de la función interaccion_usuario

/* permite al usuario utilizar las teclas [como letras alfabeticas, valores numéricos (generalmente, enteros positivos)
   y/o símbolos concretos] del teclado */
void interpretar_comandoTeclado(unsigned char tecla, int x, int y) {
    // recibe señal si el usuario desea alejar o acercar 
    // la cámara hacia un objeto determinado (i.e. el sólido de revolución)
    if ( tecla == '+' ) zoom += 0.57;
    if ( tecla == '-' ) zoom -= 0.57; 

    // comprueba qué estado de visualización prefiere 
    // el usuario ante el objeto o cuerpo sólido a construir
    if ( tecla == 'a' || tecla == 'A' ) modo_representacion_wire = true;  // Alambrado
    if ( tecla == 's' || tecla == 'S' ) modo_representacion_wire = false; // Sólido

    /* 
        comprueba si el usuario desear hacer cambios en el 
        tamaño del sólido, según en el eje seleccionado (X ó Y)
    */
    if ( tecla == 'x' || tecla == 'X' ) esActivadoDimensionEjeX = true;
    if ( tecla == 'y' || tecla == 'Y' ) esActivadoDimensionEjeX = false;

    // examina si el usuario desea cambiar 
    // aspectos o niveles de sombreado al sólido construido
    if ( tecla == 'F' || tecla == 'f' ) activarSombreadoFLAT = true;
    if ( tecla == 'T' || tecla == 't' ) activarSombreadoFLAT = false;

    // si el usuario ingresó la tecla ENTER
    if ( tecla == 13 ) {
        // si existe algún dato ya impreso en la terminal del usuario, borra o limpialo completamente
        limpiar_pantalla(); 
        // muestra, por tanto, las opciones que puede seleccionar el mismo usuario
        exponer_opcionesGeometricas(); 
    }

    // si el usuario desea salir del programa...
    if ( tecla == 27 ) {
        limpiar_pantalla();
        exit(0);

        desplegarModoApagar();
    }

    // verifica si el usuario ingresó la tecla SPACE
    if ( tecla == ' ' ) mostrar_manual_de_usuario();

    glutPostRedisplay(); // Redibuja y muestralo nuevamente (sin interrumpir las características de OpenGL)

} // fin de la función interpretar_comandoTeclado

/* como eventos anteriores, el usuario puede utilizar el ratón (llamado como "mouse") del computador
   para realizar ciertos cambios en el sólido construido/diseñado [para este caso, aumentar o disminuir su magnitud]*/
void procesar_entradaMouse(int boton, int estado, int x, int y) {
    // verifica que si el botón introducido es el izquierdo del ratón
    if ( ( boton == GLUT_LEFT_BUTTON ) && ( estado == GLUT_DOWN ) ) {
        // verifica si el usuario seleccionó 
        // reducir el tamaño del sólido en el eje X
        if ( esActivadoDimensionEjeX ) alterar_dimension_EjeX -= 0.025;
        else                           alterar_dimension_EjeY -= 0.025; // otro caso, eligió la dimensión definido en el eje Y
    }
    // de lo contrario, es posible que presionó el botón derecho del ratón
    if ( ( boton == GLUT_RIGHT_BUTTON ) && ( estado == GLUT_DOWN ) ) {
        // nuevamente verifica hacia qué dimensión 
        // del sólido desea aumentar el usuario
        if ( esActivadoDimensionEjeX ) alterar_dimension_EjeX += 0.025;
        else                           alterar_dimension_EjeY += 0.025;
    }

    glutPostRedisplay();

} // fin de la función procesar_entradaMouse

/* función única para configurar iluminación y material
   para la esfera (primer sólido de revolución) */
void aplicarLucesYMaterialEsfera() {
    luz_posicion[0] = 0.04f; luz_posicion[1] = 0.2f;
    luz_posicion[2] = 0.03f; luz_posicion[3] = 0.0f;

    luz_ambiental[0] = 0.25f; luz_ambiental[1] = 0.55f;
    luz_ambiental[2] = 0.65f; luz_ambiental[3] = 1.0f;

    luz_difusa[0] = 0.05f; luz_difusa[1] = 0.45f;
    luz_difusa[2] = 0.4f;  luz_difusa[3] = 1.0f;

    material_difusa[0] = 0.3f; material_difusa[1] = 0.4f;
    material_difusa[2] = 0.4f; material_difusa[3] = 1.0f;

    material_especular[0] = 0.3f; material_especular[1] = 0.3f;
    material_especular[2] = 0.4f; material_especular[3] = 0.0f;

    material_emission[0] = 0.03f; material_emission[1] = 0.3f;
    material_emission[2] = 0.4f;  material_emission[3] = 0.0f;

    material_ambiental[0] = 0.3f;  material_ambiental[1] = 0.3f;
    material_ambiental[2] = 0.55f; material_ambiental[3] = 1.0f; 

    // Quita la transparencia para este objeto sólido concreto
    glDisable(GL_BLEND);
    glDepthMask(GL_TRUE);

} // fin de la función aplicarLucesYMaterialEsfera

/* determina valores precisos para emitir luz direccional blanca
   para el resto de los sólidos de revolución (exceptuando la esfera) */
void establecer_iluminacion_restante() {
    luz_posicion[0] = 1.0f; luz_posicion[1] = 1.0f;
    luz_posicion[2] = 1.0f; luz_posicion[3] = 0.0f;

    luz_ambiental[0] = 0.2f; luz_ambiental[1] = 0.2f;
    luz_ambiental[2] = 0.2f; luz_ambiental[3] = 1.0f;

    luz_difusa[0] = luz_difusa[1] = luz_difusa[2] = luz_difusa[3] = 1.0f;

    luz_especular[0] = luz_especular[1] = luz_especular[2] = luz_especular[3] = 1.0f;

} // fin de la función establecer_iluminacion_restante

/* determina valores RGBA específicos para ofrecer características
   o apariencia física semejantes al de cristal (aplicado únicamente
   al tercer sólido de revolución: Gota de Agua Asimétrica) */
void definirParametros_cristalAsimetrico() {
    // establece tonos azulados muy tenues (alrededor de 30% de opacidad [i.e. Alpha = 0.3])
    material_ambiental[0] = 0.1f; material_ambiental[1] = 0.15f;
    material_ambiental[1] = 0.2f; material_ambiental[3] = 0.3f;

    material_difusa[0] = 0.7f; material_difusa[1] = 0.8f;
    material_difusa[2] = 0.9f; material_difusa[3] = 0.3f;
    
    // Habilita una similitud al reflejo blanco puro
    material_especular[0] = material_especular[1] = material_especular[2] = material_especular[3] = 1.0f;
    nivel_reflectancia    = 110.f; // destello agudísimo

    // proporciona transparencia al objeto
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE);

} // fin de la función definirParametros_cristalAsimetrico

/* configura valores específicos (y estados OpenGL) para ofrecer similitudes 
   y efectos cuya apariencia igualan al de cartón cuya aplicación será 
   para el segundo sólido de revolución: Cono Truncado */
void establecerMaterial_cartonCono() {
    // proporciona tonos poco más o menos baige/madera, totalmente opacos [i.e. Alpha = 1.0]
    material_ambiental[0] = 0.4f; material_ambiental[1] = 0.3f;
    material_ambiental[2] = 0.2;  material_ambiental[3] = 1.0f;

    material_difusa[0] = 0.8f; material_difusa[1] = 0.7f;
    material_difusa[2] = 0.5f; material_difusa[3] = 1.0f;

    material_especular[0] = material_especular[1] = material_especular[2] = 0.05f;
    material_especular[3] = 1.0f;
    nivel_reflectancia    = 0.0f; // ofrece una luz dispersa uniformemente 

    // desactiva, por tanto, la transparencia 
    glDisable(GL_BLEND);
    glDepthMask(GL_TRUE);

} // fin de la función establecerMaterial_cartonCono

/* ajustes necesarias para brindar aspectos metalíticos y aspecto mate
   que serán aplicados, posteriormente, al último sólido de revolución: Cilindro */
void aplicarPropiedadesMetalicas_cilindro() {
    // proporciona tonos grises/plateados (totalmente opacos)
    material_ambiental[0] = material_ambiental[1] = material_ambiental[2] = 0.2f;
    material_ambiental[3] = 1.0f;

    material_difusa[0] = material_difusa[1] = 0.5f;
    material_difusa[2] = 0.55f; material_ambiental[3] = 1.0f;

    // aspecto atenuado
    material_especular[0] = material_especular[1] = material_especular[2] = 0.7f;
    material_especular[3] = 1.0f;
    nivel_reflectancia    = 15.0f; // ahora el destello se esparce creando de esta manera el efecto "mate"

    // desactiva la transparencia (i.e. no es necesario aplicarlo)
    glDisable(GL_BLEND);
    glDepthMask(GL_TRUE);

} // fin de la función aplicarPropiedadesMetalicas_cilindro
