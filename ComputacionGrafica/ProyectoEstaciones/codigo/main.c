#include <windows.h>  //Inclusion de variables de windows
#include <glut.h>	//Inclusion de GLUT
#include <math.h>	//Inclusion de GL
#include <stdio.h>
#include <gl/gl.h>
#include <gl/glu.h>
#include <time.h>
#include "defini.h"
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h> //Inclusion de librerias para leer imágenes

//Inclusion de librerias auxiliares
const int W_WIdTH = 1500;  //Ancho de la ventana
const int W_HEIGHT = 1000; //Alto de la ventana

#define GL_PI 3.14f
#define numCopos 50

//Booleanos para controlar qué estacion es
boolean otonho = TRUE; //Empieza en otoño
boolean primavera = FALSE;
boolean verano = FALSE;
boolean invierno = FALSE;

//Valores para inicializar los colores de las luces
float color_luz_ambiente[3] = { 1, 1, 1 }; 
float color_luz_difusa[3] = { 1, 1, 1 }; 
float color_luz_especular[3] = { 1, 1, 1 }; 

/* Estructura para definir los colores de las luces según la estación
typedef struct {
	float color_luz_difusa1, color_luz_difusa2, color_luz_difusa3;
	float color_luz_ambiente1, color_luz_ambiente2, color_luz_ambiente3;
	float color_luz_especular1, color_luz_especular2, color_luz_especular3;
} Estacion;
*/

Estacion otonhoEstacion = { 0.8, 0.35, 0.1, 0.1, 0.05, 0.02 , 0.2, 0.1, 0.5 };
Estacion primaveraEstacion = { 0.9, 0.7, 0.8, 0.3, 0.2, 0.3, 0.5, 0.4, 0.5  };
Estacion veranoEstacion = { 1, 0.9, 0.4, 0.2, 0.2, 0.1, 0.8, 0.8, 0.5 };
Estacion inviernoEstacion = { 0.3, 0.4, 0.6 , 0.2, 0.3, 0.4 , 0.05, 0.05, 1 };

/* Estructura para definir los objetos
typedef struct {
	float escalaX;   // Escalado en el eje X
	float escalaY;   // Escalado en el eje Y
	float escalaZ;   // Escalado en el eje Z
	float angulo;    // Ángulo de rotación
	float rotacionX; // Rotación en el eje X
	float rotacionY; // Rotación en el eje Y
	float rotacionZ; // Rotación en el eje Z
	float trasladaX; // Traslación en el eje X
	float trasladaY; // Traslación en el eje Y
	float trasladaZ; // Traslación en el eje Z
	float velocidad;
	int listaRender;
	int text; // Textura del objeto
	char* nombreText; // Nombre del objeto
} Objeto;
*/

//Suelo
Objeto suelo = { 100, 1, 100, 0, 0, 0, 0, 0, 0, 0 , 0, 0, 0, "sueloOtonho" };

//Tronco
Objeto tronco = { 1, 1, 1, -90, 1, 0, 0, 0, 0.5, 0.5 , 0, 0, 0, "tronco.jpg" };

//Ramas principales
Objeto rama1 = { 0.5, 0.5, 0.2, -45, 1, 0, 0, 0, 25, 0, 0, 0, 0, "tronco.jpg"};
Objeto rama2 = { 0.5, 0.5, 0.2, -60, 1.5, 1, 0, 0, 30, 0, 0, 0, 0, "tronco.jpg" };
Objeto rama3 = { 0.5, 0.5, 0.2, -145, 1, 0, 0, 0, 32, 0, 0, 0, 0, "tronco.jpg" };
Objeto rama4 = { 0.4, 0.4, 0.2, -147, 1, 0, 1, 0, 30, 0 , 0, 0, 0, "tronco.jpg" };
Objeto rama5 = { 0.3, 0.4, 0.2, -80, 1, 0, 1, 0, 32, 0 , 0, 0, 0, "tronco.jpg" };
Objeto rama6 = { 0.5, 0.4, 0.2, -127, 1, 0, -0.5, 0, 29, 0, 0 , 0, 0, "tronco.jpg" };

//Ramas secundarias
Objeto rama7 = { 0.2, 0.2, 0.1, -90, 1, 0,1, 6, 33, 0.5, 0 , 0, 0, "tronco.jpg" };
Objeto rama8 = { 0.2, 0.2, 0.1, -145, 1, -1, 0, 4, 32, 0, 0, 0, 0, "tronco.jpg" };
Objeto rama9 = { 0.2, 0.2, 0.1, -120, 1, 0, 0, -4, 33, -2, 0, 0, 0, "tronco.jpg" };
Objeto rama10 = { 0.2, 0.2, 0.1, -100, 1, 1 ,1, 0.3, 30, 4.5, 0, 0, 0, "tronco.jpg" };

//Array de ramas
Objeto* arrayRamas[] = { &rama1, &rama2, &rama3, &rama4, &rama5, &rama6, &rama7, &rama8, &rama9, &rama10 };

//Hojas caídas (otoño) pétalos (primavera)
Objeto hoja1 = { 2, 2, 2, 0, 0, 0, 0, 6, 25, 0 ,1, 0, 0, "" };
Objeto hoja2 = { 1.5, 1.5, 1.5, 0, 0, 0, 0, -7, 7, 6 , 1, 0, 0, "" };
Objeto hoja3 = { 1.5, 1.5, 1.5, 0, 0, 0, 0, 1, 20, -8 , 0.8, 0, 0, "" };
Objeto hoja4 = { 2, 2, 2, 0, 0, 0 ,0, 4, 2, 9 , 0.8, 0, 0, "" };
Objeto hoja5 = { 2.5,2.5,2.5, 0, 0, 0, 0, -4, 15, -6 , 0.6, 0, 0, "" };

//Array de hojas caídas
Objeto* arrayHojasCaidas[] = { &hoja1, &hoja2, &hoja3, &hoja4, &hoja5};

//Hojas estaticas (otoño)
Objeto hoja6 = { 2, 2, 2, 0, 0, 0, 0, 4, 33, -3,0.5 , 0, 0, "hojaOtonho.png" };
Objeto hoja7 = { 1.5, 1.5, 1.5, 0, 0, 0, 0, -3.8, 35, 5 , 0.2 , 0,  0, "hojaOtonho.png" };
Objeto hoja8 = { 1.5, 1.5, 1.5, 0, 0, 0, 0, -3, 35, -4 , 0.2, 0,  0, "hojaOtonho.png" };
Objeto hoja9 = { 2, 2, 2, 0, 0, 0 ,0, -1, 29, 6 , 0.4, 0,  0, "hojaOtonho.png" };
Objeto hoja10 = { 1,1,1, 0, 0, 0, 0, 6.5, 32.5, 1.8 , 0.3, 0,  0, "hojaOtonho.png" };

//Array de hojas caídas
Objeto* arrayHojasEstaticas[] = { &hoja6, &hoja7, &hoja8, &hoja9, &hoja10 };

//Copas de los arboles
Objeto copa1 = { 7, 7, 7, 0, 0, 0, 0, 2, 35, 0 , 0, 0, 0, "" };
Objeto copa2 = { 7, 7, 7, 0, 0, 0, 0, 4, 30, 0 , 0 , 0, 0, "" };
Objeto copa3 = { 7, 7, 7, 0, 0, 0, 0, 0, 35, -3 , 0 , 0, 0, "" };
Objeto copa4 = { 7, 7, 7, 0, 0, 0, 0, -3, 33, 0 , 0 , 0, 0, "" };
Objeto copa5 = { 7, 7, 7, 0, 0, 0, 0, 0, 33, 4 , 0, 0, 0, "" };
Objeto copa6 = { 7, 7, 7, 0, 0, 0, 0, 0, 40, 0 , 0, 0, 0, "" };

//Array de copas
Objeto* arrayCopas[] = { &copa1, &copa2, &copa3, &copa4, &copa5, &copa6 };

//Copos de nieve
Objeto copos[numCopos];

//Array de copos de nieve
Objeto* arrayCopos[numCopos];
//Funciones para inicializar los copos de nieve en posiciones y velocidades aleatorias
void inicializarCopos() {
	srand(time(NULL)); // Semilla aleatoria

	for (int i = 0; i < numCopos; i++) {
		copos[i].escalaX = 0.5f;
		copos[i].escalaY = 0.5f;
		copos[i].escalaZ = 0.5f;
		copos[i].angulo = 0.0f;
		copos[i].rotacionX = 0.0f;
		copos[i].rotacionY = 0.0f;
		copos[i].rotacionZ = 0.0f;

		copos[i].trasladaX = ((float)rand() / RAND_MAX) * 100.0f - 50.0f; // Entre -50 y 50
		copos[i].trasladaZ = ((float)rand() / RAND_MAX) * 100.0f - 50.0f; // Entre -50 y 50
		copos[i].trasladaY = ((float)rand() / RAND_MAX) * 40.0f;    // Entre 0 y 32

		copos[i].velocidad = 0.1f + ((float)rand() / RAND_MAX) * 0.35f; // Entre 0.01 y 0.03
		copos[i].listaRender = 0;
		copos[i].text = 0;
		
		copos[i].nombreText = "copo.jpg"; // Nombre de la textura

		arrayCopos[i] = &copos[i]; // Asignar la dirección del copo al array
	}
}

//Función para cargar texturas
int myCargaTexturas(char* nombre) {
	int textura;

	glGenTextures(1, &textura); // Generar un identificador de textura
	glBindTexture(GL_TEXTURE_2D, textura); // Vincular la textura

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT); // Repetir la textura
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR); 
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	int ancho, alto, nrChannels;

	unsigned char* data = stbi_load(nombre, &ancho, &alto, &nrChannels, 0);

	if (data) {
		if (nrChannels == 3) { // Si la imagen tiene 3 canales (RGB)
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, ancho, alto, 0, GL_RGB, GL_UNSIGNED_BYTE, data);//sin mipmap convierto en una textura RGB
			//glBuild2DMipmaps(GL_TEXTURE_2D, GL_RGB, ancho, alto, GL_RGB,GL_UNSIGNED_BYTE,data); //Con mipmaps
		}
		else if (nrChannels == 4) { // Si la imagen tiene 4 canales (RGBA)
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, ancho, alto, 0, GL_RGBA, GL_UNSIGNED_BYTE, data); //sin mipmap convierto en una textura RGB
			
			//glBuild2DMipmaps(GL_TEXTURE_2D, GL_RGBA, ancho, alto, GL_RGBA,GL_UNSIGNED_BYTE,data); //Con mipmaps
		}
	}
	else {
		printf("Error al cargar la textura %s\n", nombre);
	}
	
	stbi_image_free(data); // Liberar la memoria de la imagen
	stbi_set_flip_vertically_on_load(1); // Voltear la imagen verticalmente

	return textura;
}

//Función para mover las hojas de otoño, los pétalos de primavera y los copos de nieve
void MovimientoHojas(Objeto* hoja) {
	// Actualizar los ángulos de traslación y rotación	
	hoja->trasladaY -= hoja->velocidad; // Desplazamiento en el eje Y
	if (hoja->trasladaY < 0) {
		hoja->trasladaY = 32;
	}
}

void myMovimiento() {
	// Actualizar los movimientos de los elementos
	for (int i = 0; i < 5; i++) {
		MovimientoHojas(arrayHojasCaidas[i]); // Llamar a la función de movimiento para cada hoja de otoño o pétalo de primavera
	}
	for (int i = 0; i < numCopos; i++) {
		MovimientoHojas(arrayCopos[i]); // Llamar a la función de movimiento para cada copo de nieve
	}
	glutPostRedisplay();

	glutTimerFunc(MYTIEMPO, myMovimiento, 10); // Llamar a la función de movimiento cada MYTIEMPO milisegundos
}

//Función para inicializar las luces según la estación
void setLuces(Estacion estacion) {
	color_luz_difusa[0] = estacion.color_luz_difusa1;
	color_luz_difusa[1] = estacion.color_luz_difusa2;
	color_luz_difusa[2] = estacion.color_luz_difusa3;

	color_luz_ambiente[0] = estacion.color_luz_ambiente1;
	color_luz_ambiente[1] = estacion.color_luz_ambiente2;
	color_luz_ambiente[2] = estacion.color_luz_ambiente3;

	color_luz_especular[0] = estacion.color_luz_especular1;
	color_luz_especular[1] = estacion.color_luz_especular2;
	color_luz_especular[2] = estacion.color_luz_especular3;
}

//Función dibujar los elementos
void drawElemento(Objeto elemento) {
	glPushMatrix();
		glTranslatef(elemento.trasladaX, elemento.trasladaY, elemento.trasladaZ);
		glRotatef(elemento.angulo, elemento.rotacionX, elemento.rotacionY, elemento.rotacionZ);
		glScalef(elemento.escalaX, elemento.escalaY, elemento.escalaZ);
		glColor3f(1, 1, 1); // Color blanco 
		glBindTexture(GL_TEXTURE_2D, elemento.text);
		glCallList(elemento.listaRender); // Llamar a la lista de renderizado
		glBindTexture(GL_TEXTURE_2D, 0); // Desvincular la textura
	glPopMatrix();
}

void myDisplay(void)
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	glEnable(GL_LIGHTING);
	initLuces(); // Llamar a la función de inicialización de luces para que se cambie el color de la luz según la estación

	glMatrixMode(GL_MODELVIEW); // Seleccionar la matriz de modelado
	glLoadIdentity(); // Cargar la matriz identidad

	myCamara(); // Llamar a la función de cámara para establecer la vista

	refrescar(); //Cargar las texturas para que se cambien al cambiar de estación

	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

	drawElemento(tronco); // Llamar a la función de dibujar el tronco

	// Llamar a la función de dibujar las ramas
	for (int i = 0; i < 10; i++) {
		drawElemento(*arrayRamas[i]);
	}

	if (otonho) { //si es otoño
		setLuces(otonhoEstacion); // Cambiar el color de la luz en otoño

		for (int i = 0; i < 5; i++) {
			drawElemento(*arrayHojasCaidas[i]); // Llamar a la función de dibujar las hojas caídas
		}

		for (int i = 0; i < 5; i++) {
			drawElemento(*arrayHojasEstaticas[i]); // Llamar a la función de dibujar las hojas estáticas
		}
	}

	else if (primavera) { //si es primavera
		setLuces(primaveraEstacion); // Cambiar el color de la luz  en primavera

		for (int i = 0; i < 5; i++) {
			drawElemento(*arrayHojasCaidas[i]); // Llamar a la función de dibujar las hojas caida
		}
		for (int i = 0; i < 6; i++) {
			drawElemento(*arrayCopas[i]); // Llamar a la función de dibujar las copas
		}
	}

	else if (verano) { //si es verano
		setLuces(veranoEstacion); // Cambiar el color de la luz en verano

		for (int i = 0; i < 6; i++) {
			drawElemento(*arrayCopas[i]); // Llamar a la función de dibujar las copas
		}
	}
	 
	else if (invierno) { //si es invierno
		setLuces(inviernoEstacion); // Cambiar el color de la luz en invierno

		for (int i = 0; i < numCopos; i++) {
			drawElemento(*arrayCopos[i]); // Llamar a la función de dibujar los copos de nieve
		}

	}

	drawElemento(suelo); // Llamar a la función de dibujar el suelo

	// Limpiar e intercambiar buffers
	glFlush(); 
	glutSwapBuffers(); 

}

int initOpenGl() { // Inicializar OpenGL
	glClearDepth(1.0f); // Establecer el valor de profundidad
	glEnable(GL_DEPTH_TEST); 
	glEnable(GL_CULL_FACE); 
	glEnable(GL_NORMALIZE); 
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f); 

	//Texturas
	glEnable(GL_TEXTURE_2D); // Habilitar texturas

	//Sombras
	glShadeModel(GL_SMOOTH);

	glEnable(GL_ALPHA_TEST);
	glAlphaFunc(GL_GREATER, 0.1f); // Solo se dibujan píxeles con alpha > 0.1 (para las texturas con transparencia)

	return 1;
}

int initObjetos() {
	inicializarCopos(); // Inicializar los copos de nieve

	//LISTAS DE RENDERIZADO
	suelo.listaRender = myCuadradoXZ();
	tronco.listaRender = myCilindro();
	for (int i = 0; i < 10; i++) { 
		arrayRamas[i]->listaRender = myCilindro();
	}
	for (int i = 0; i < 5; i++) {
		arrayHojasCaidas[i]->listaRender = DrawHoja();
		arrayHojasEstaticas[i]->listaRender = DrawHoja();
	}
	for (int i = 0; i < 6; i++) {
		arrayCopas[i]->listaRender = myEsfera();
	}
	for (int i = 0; i < numCopos; i++) {
		arrayCopos[i]->listaRender = myEsfera();
	}

	//TEXTURAS
	tronco.text = myCargaTexturas(tronco.nombreText);
	suelo.text = myCargaTexturas(tronco.nombreText);

	for (int i = 0; i < 10; i++) {
		arrayRamas[i]->text = myCargaTexturas(arrayRamas[i]->nombreText);
	}
	for (int i = 0; i < 5; i++) {
		arrayHojasCaidas[i]->nombreText = "hojaOtonho.png";
		arrayHojasCaidas[i]->text = myCargaTexturas(arrayHojasCaidas[i]->nombreText);
	}
	for (int i = 0; i < 5; i++) {
		arrayHojasEstaticas[i]->text = myCargaTexturas(arrayHojasEstaticas[i]->nombreText);
	}
	for (int i = 0; i < 6; i++) {
		arrayCopas[i]->nombreText = "copaVerano.jpg";
		arrayCopas[i]->text = myCargaTexturas(arrayCopas[i]->nombreText);
	}

	for (int i = 0; i < numCopos; i++) {
		arrayCopos[i]->text = myCargaTexturas(arrayCopos[i]->nombreText);
	}

}

//Función para refrescar las texturas según la estación
int refrescar() {
	if (verano) {
		suelo.text = myCargaTexturas("sueloVerano.jpg");
		for (int i = 0; i < 6; i++) {
			arrayCopas[i]->nombreText = "copaVerano.jpg";
			arrayCopas[i]->text = myCargaTexturas(arrayCopas[i]->nombreText);
		}
	}
	else if (otonho) {
		suelo.text = myCargaTexturas("sueloOtonho.jpg");
		for (int i = 0; i < 5; i++) {
			arrayHojasCaidas[i]->nombreText = "hojaOtonho.png";
			arrayHojasCaidas[i]->text = myCargaTexturas(arrayHojasCaidas[i]->nombreText);
		}
	}
	else if (invierno) {
		suelo.text = myCargaTexturas("sueloInvierno.jpg");
	}
	else if (primavera) {
		suelo.text = myCargaTexturas("sueloPrimavera.jpg");
		for (int i = 0; i < 5; i++) {
			arrayHojasCaidas[i]->nombreText = "hojaP.png";
			arrayHojasCaidas[i]->text = myCargaTexturas(arrayHojasCaidas[i]->nombreText);
		}
		for (int i = 0; i < 6; i++) {
			arrayCopas[i]->nombreText = "copaPrimavera.jpg";
			arrayCopas[i]->text = myCargaTexturas(arrayCopas[i]->nombreText);
		}
	}
}

int initLuces() {
	// Variables de iluminación
	GLfloat luzAmbiente[] = { color_luz_ambiente[0], color_luz_ambiente[1], color_luz_ambiente[2], 1.0f }; // Luz ambiente: viene de cualquier parte

	GLfloat luzDifusa[] = { color_luz_difusa[0], color_luz_difusa[1], color_luz_difusa[2], 1.0f, 1.0f}; // Luz difusa: viene de una dirección (blanca)
	//GLfloat luzDifusa[] = { 1.0f, .0f, .0f, 1.0f };// Más roja

	GLfloat luzEspecular[] = { color_luz_especular[0], color_luz_especular[1], color_luz_especular[2], 1.0f }; // Luz especular
	GLfloat especularRef[] = { .2f, .2f, .2f, 1.0f }; //Componente reflexiva
	//GLfloat especularRef[] = { .9f, .9f, .9f, 1.0f }; //Brillo de la zona especular mayor

	//Variables de definición de la posición del foco y dirección de iluminación
	GLfloat posicionFoco[] = { 100.0f, 100.0f, 100.0f, 1.0f }; // Posición del foco: de donde viene la luz
	GLfloat SpotDirection[] = { 1.0f, 1.0f, 1.0f }; // Dirección del foco

	//Definimos las iluminaciones
	//Creamos la luz 0
	glLightfv(GL_LIGHT0, GL_AMBIENT, luzAmbiente); // Configurar luz ambiental
	glLightfv(GL_LIGHT0, GL_DIFFUSE, luzDifusa); // Configurar luz difusa
	glLightfv(GL_LIGHT0, GL_SPECULAR, luzEspecular); // Configurar luz especular
	glLightfv(GL_LIGHT0, GL_POSITION, posicionFoco); // Configurar posición del foco
	glLightfv(GL_LIGHT0, GL_SPOT_DIRECTION, SpotDirection); // Ángulo de corte del foco

	//Efectos de foco
	glLightf(GL_LIGHT0, GL_SPOT_CUTOFF, 179.0f); // Configurar posición de la luz con 179 porque a veces 180 falla

	//Activamos las luces
	glEnable(GL_LIGHTING); // Habilitar iluminación
	glEnable(GL_LIGHT0);

	//Definimos el seguimiento del color como propiedad luminosa de los materiales
	glEnable(GL_COLOR_MATERIAL); // Habilitar color de material
	glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE); // Configurar material para el color ambiente y difuso

	//Definimos las propiedades del brillo metálico
	glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, especularRef); // Configurar material especular

}

int main(int argc, char** argv)
{
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);

	//Inicializa el tamaño de la funcion
	glutInitWindowSize(W_WIdTH, W_HEIGHT);
	//Inicializacion de la ventana en una determinada posicion
	glutInitWindowPosition(50, 50);
	
	//Nombre de la ventana
	glutCreateWindow("Arbol estaciones");

	initOpenGl();

	//Eventos
	glutKeyboardFunc(myTeclado);
	glutSpecialFunc(myTeclasespeciales);

	//Funcion de dibujo
	glutDisplayFunc(myDisplay);
	
	//Mis inicializaciones
	initObjetos();
	initLuces();

	//Empieza en bucle principal
	myMovimiento();
	myCamara();
	glutMainLoop();

	
	return 0;
}