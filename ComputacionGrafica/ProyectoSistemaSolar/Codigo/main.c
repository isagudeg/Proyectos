#include <windows.h>  //Inclusion de variables de windows
#include <glut.h>	//Inclusion de GLUT
#include <math.h>	//Inclusion de GL
#include <stdio.h>
#include <gl/gl.h>
#include <gl/glu.h>
#include "defini.h"
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h> //Inclusion de librerias para leer imágenes

//Inclusion de librerias auxiliares
const int W_WIdTH = 1500;  //Ancho de la ventana
const int W_HEIGHT = 1000; //Alto de la ventana

#define GL_PI 3.14f

//Angulos de rotacion
static GLfloat xRot = 0.0f;
static GLfloat yRot = 0.0f;

/* ESTRUCTURA DE PLANETAS
typedef struct
{
	float distancia; 
	float velocidad_trans;
	float angulo_trans;
	float velocidad_rot;
	float angulo_rot;
	int tamano;
	int listarender;
	float color[3];
	boolean satelite;
	int text;
	char* n_text;
}objeto;
*/

//defino los objetos del sistema solar	
objeto sol = { 0, 0, 0, 1, 0 , 200, 0 ,{1,1,1}, FALSE,0, "sol.jpg"};
objeto mercurio = { 250, 1, 0, 10, 0, 30, 0, {1, 1, 1}, FALSE, 0, "mercurio.jpg" };
objeto venus = { 400, 3, 0, 10, 0, 65, 0, {1,1,1}, FALSE, 0, "venus.jpg" };
objeto tierra = { 700, 5, 0, 10, 0, 80, 0 ,{1,1, 1}, FALSE, 0, "tierra.jpg" };
objeto luna = { 200, 8, 0, 20, 0, 20, 0, {1,1,1}, TRUE , 0, "luna.jpg" };
objeto ISS = { 120, 4, 180, 20, 0, 10, 0, {1, 1, 1}, TRUE, 0 , "ISS.jpg" };
objeto marte = { 1000, 6, 0, 10, 0, 55, 0, {1,1,1}, FALSE, 0 , "marte.jpg" };
objeto jupiter = { 1500,  6, 0, 10, 0, 100, 0, {1, 1, 1}, FALSE, 0, "jupiter.jpg" };
objeto saturno = { 1900, 5, 0, 10, 0, 90, 0, {1, 1, 1}, FALSE, 0, "saturno.jpg" };
objeto urano = { 2500, 4, 0, 10, 0, 85, 0, {1, 1, 1}, FALSE, 0, "urano.jpg" }; 
objeto neptuno = { 2900, 2, 0, 10, 0, 80, 0, {1, 1, 1}, FALSE, 0, "neptuno.jpg" };

objeto* planetas[] = { &sol, &mercurio, &venus, &tierra, &marte, &jupiter, &saturno, &urano, &neptuno, &luna, &ISS};

camara = 1; //Inicializamos la camara libre

boolean Orbitas = TRUE; // Se inicializa en true para que sean visibles
boolean luzEncendida = TRUE; // Se inicializa en true para que la luz esté encendida

int myCargaTexturas(char* nombre) {
	int textura;

	glGenTextures(1, &textura); // Generar un identificador de textura
	glBindTexture(GL_TEXTURE_2D, textura);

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

void dibujarPlaneta(objeto cuerpo, objeto padre) {
	glPushMatrix();
		glTranslatef(padre.distancia * cos(padre.angulo_trans * CR), 0, padre.distancia * sin(padre.angulo_trans * CR)); // Transladamos primero el planeta a la posición de su padre
			glPushMatrix();
				glTranslatef(cuerpo.distancia * cos(cuerpo.angulo_trans * CR), 0, cuerpo.distancia * sin(cuerpo.angulo_trans * CR)); // Posicionamos el cuerpo en su propia órbita
					glPushMatrix();
						glRotatef(cuerpo.angulo_rot, 0.0, 1.0, 0.0);// Rotación del cuerpo sobre su eje
						myEjes();// Dibuja los ejes
						glScalef(cuerpo.tamano, cuerpo.tamano, cuerpo.tamano);// Escala el cuerpo según su tamaño
						glColor3f(cuerpo.color[0], cuerpo.color[1], cuerpo.color[2]);// Define el color del cuerpo
						glBindTexture(GL_TEXTURE_2D, cuerpo.text); // Asignar la textura
						glCallList(cuerpo.listarender);// Renderiza el cuerpo
						glBindTexture(GL_TEXTURE_2D, 0); // Desvincular la textura para los objetos que no usan textura
					glPopMatrix();
			glPopMatrix();
	glPopMatrix();
}

void dibujarOrbita(float radio) {
	int segmentos = 100;  // Cantidad de líneas para aproximar el círculo
	glBegin(GL_LINE_LOOP);
	glColor3f(1.0, 1.0, 1.0);  // Color blanco 

	for (int i = 0; i < segmentos; i++) { // Dibujar cada línea
		float theta = 2.0f * GL_PI * (float)i / (float)segmentos; // Ángulo actual
		float x = radio * cos(theta);
		float z = radio * sin(theta);
		glVertex3f(x, 0.0f, z);
	}

	glEnd();
}

void myDisplay(void)
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	// Selección de la cámara
	switch (camara) {
		case 1: myCamara(); break;
		case 2: myTelescopio(tierra, sol); break;
		case 3: myTelescopio(tierra, mercurio); break;
		case 4: myTelescopio(tierra, marte); break;
		case 5: myTelescopio(tierra, ISS); break;
		case 6: myTelescopio(tierra, luna); break;
		case 7: myTelescopio(tierra, venus); break;
		case 8: myTelescopio(tierra, jupiter); break;
		case 9: myTelescopio(tierra, saturno); break;
		case 10: myTelescopio(tierra, urano); break;
		case 11: myTelescopio(tierra, neptuno); break;
		case 12: myTelescopio(luna, tierra ); break;
		case 13: myTelescopio(ISS, tierra); break;
		case 14: mirarPlaneta(mercurio); break;
		case 15: mirarPlaneta(venus); break;
		case 16: mirarPlaneta(tierra); break;
		case 17: mirarPlaneta(marte); break;
		case 18: mirarPlaneta(jupiter); break;
		case 19: mirarPlaneta(saturno); break;
		case 20: mirarPlaneta(urano); break;
		case 21: mirarPlaneta(neptuno); break;


	}

	glMatrixMode(GL_MODELVIEW); // Seleccionar la matriz de modelado
	glLoadIdentity(); // Cargar la matriz identidad

	glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

	// DIBUJAR PLANETAS
	//Dibujar los que orbitan alrededor del sol
	for (int i = 0; i < 9; i++) {
		if (i == 0) { // Si es el sol
			if (luzEncendida) glDisable(GL_LIGHTING);// Desactivar la iluminación antes del sol
		}
		dibujarPlaneta(*planetas[i], sol);
		if (i == 0) { // Si es el sol
			if (luzEncendida) glEnable(GL_LIGHTING); // Activar la iluminación despues el sol
		}
	}
	//Dibujar los que orbitan alrededor de la tierra
	for (int i = 9; i < 11; i++) {
		dibujarPlaneta(*planetas[i], tierra);
	}

	// Dibujar las órbitas
	if (Orbitas) { //Si la variable Orbitas es TRUE, dibujar las órbitas
		for (int i = 0; i < 9; i++) {
			dibujarOrbita(planetas[i]->distancia);
		}
	}

	// Limpiar e intercambiar buffers
	glFlush(); 
	glutSwapBuffers(); 
}

void MovimientoPlaneta(objeto *planeta) {
	// Actualizar los ángulos de traslación y rotación	
	planeta->angulo_trans += planeta->velocidad_trans;
	if (planeta->angulo_trans > 360) {
		planeta->angulo_trans -= 360;
	}

	planeta->angulo_rot += planeta->velocidad_rot;
	if (planeta->angulo_rot > 360) {
		planeta->angulo_rot -= 360;
	}
}


void myMovimiento() {
	// Actualizar los movimientos de los planetas
	MovimientoPlaneta(&sol);MovimientoPlaneta(&mercurio);MovimientoPlaneta(&venus);MovimientoPlaneta(&tierra);MovimientoPlaneta(&luna);MovimientoPlaneta(&ISS);
	MovimientoPlaneta(&marte);MovimientoPlaneta(&jupiter);MovimientoPlaneta(&saturno);MovimientoPlaneta(&urano);MovimientoPlaneta(&neptuno);

	glutPostRedisplay();

	glutTimerFunc(MYTIEMPO, myMovimiento, 10); // Llamar a la función de movimiento cada MYTIEMPO milisegundos
}

void onMenu(int option) {
	camara = option; // Asignar opción seleccionada a la variable camara
	glutPostRedisplay(); // Redibujar escena
}

void myMenu() {
	// Submenú 1: Vista desde la Tierra
	int subMenuTelescopio = glutCreateMenu(onMenu);
	glutAddMenuEntry("Tierra a Sol", 2);
	glutAddMenuEntry("Tierra a Mercurio", 3);
	glutAddMenuEntry("Tierra a Marte", 4);
	glutAddMenuEntry("Tierra a ISS", 5);
	glutAddMenuEntry("Tierra a Luna", 6);
	glutAddMenuEntry("Tierra a Venus", 7);
	glutAddMenuEntry("Tierra a Jupiter", 8);
	glutAddMenuEntry("Tierra a Saturno", 9);
	glutAddMenuEntry("Tierra a Urano", 10);
	glutAddMenuEntry("Tierra a Neptuno", 11);
	glutAddMenuEntry("Luna a Tierra", 12);
	glutAddMenuEntry("ISS a Tierra", 13);

	// Submenú 2: Vista desde otros cuerpos
	int subMenuZoom = glutCreateMenu(onMenu);
	glutAddMenuEntry("Mercurio", 14);
	glutAddMenuEntry("Venus", 15);
	glutAddMenuEntry("Tierra", 16);
	glutAddMenuEntry("Marte", 17);
	glutAddMenuEntry("Jupiter", 18);
	glutAddMenuEntry("Saturno", 19);
	glutAddMenuEntry("Urano", 20);
	glutAddMenuEntry("Neptuno", 21);

	// Menú principal
	int menu = glutCreateMenu(onMenu);
	glutAddSubMenu("Telescopios", subMenuTelescopio);
	glutAddSubMenu("Zoom", subMenuZoom);
	glutAddMenuEntry("Camara libre", 1); // Opción directa

	glutAttachMenu(GLUT_RIGHT_BUTTON);
}


int initOpenGl() { // Inicializar OpenGL
	glClearDepth(1.0f); 
	glEnable(GL_DEPTH_TEST); 
	glEnable(GL_CULL_FACE); 
	glEnable(GL_NORMALIZE); 
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f); 

	//Texturas
	glEnable(GL_TEXTURE_2D); // Habilitar texturas


	//Sombras
	glShadeModel(GL_SMOOTH);

	return 1;
}

void initObjetos() {
	// Crear las listas de renderizado de los planetas
	//Creamos las texturas
	for (int i = 0; i < 11; i++) {
		
		planetas[i]->listarender = myEsfera(); // Crear la lista de renderizado para cada planeta
		planetas[i]->text = myCargaTexturas(planetas[i]->n_text);
	}

}

int initLuces() {
	// Variables de iluminación
	GLfloat luzAmbiente[] = { 0.0f, 0.0f, 0.0f, 1.0f }; // Luz ambiente: viene de cualquier parte
	GLfloat luzDifusa[] = { 1.0f, 1.0f, 1.0f, 1.0f }; // Luz difusa: viene de una dirección (blanca)
	//GLfloat luzDifusa[] = { 1.0f, .0f, .0f, 1.0f };// Más roja
	GLfloat luzEspecular[] = { .7f, .7f, .7f, 1.0f }; // Luz especular
	GLfloat especularRef[] = { .5f, .5f, .5f, 1.0f }; //Componente reflexiva
	//GLfloat especularRef[] = { .9f, .9f, .9f, 1.0f }; //Brillo de la zona especular mayor

	//Variables de definición de la posición del foco y dirección de iluminación
	GLfloat posicionFoco[] = { 0.0f, 0.0f, 0.0f, 1.0f }; // Posición del foco: de donde viene la luz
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
	if (luzEncendida) glEnable(GL_LIGHTING); // Habilitar iluminación
	else glDisable(GL_LIGHTING); // Desactivar iluminación
	if (luzEncendida) glEnable(GL_LIGHT0); // Habilitar luz 0
	else glDisable(GL_LIGHT0); // Desactivar luz 0

	//Definimos el seguimiento del color como propiedad luminosa de los materiales
	glEnable(GL_COLOR_MATERIAL); // Habilitar color de material
	glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE); // Configurar material para el color ambiente y difuso

	//Definimos las propiedades del brillo metálico
	glMaterialfv(GL_FRONT, GL_SPECULAR, especularRef); // Configurar material especular

}

int main(int argc, char** argv)
{
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);

	//Inicializa el tamaño de la funcion
	glutInitWindowSize(W_WIdTH, W_HEIGHT);
	//Inicializacion de la ventana en una determinada posicion
	glutInitWindowPosition(50, 50);
	
	//Nombre de la ventana
	glutCreateWindow("Mi sistema solar");

	//Funcion de dibujo
	//Eventos
	glutKeyboardFunc(myTeclado);
	glutSpecialFunc(myTeclasespeciales);
	glutDisplayFunc(myDisplay);

	//Mis inicializaciones
	initOpenGl();
	initObjetos();
	initLuces();

	//Empieza en bucle principal
	myMovimiento();
	myMenu();
	myCamara();
	glutMainLoop();
}