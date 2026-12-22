#include <windows.h>
#include <glut.h>
#include <gl/gl.h>
#include <gl/glu.h>
#include <math.h>
#include <stdio.h>
#include "defini.h"

#define INCREMENTO .01
#define DISTANCIA 4000
#define PI 3.1416

float alpha = 0;
float beta = 0;


void myCamara()
{
	//Configuracion de la matriz de proyeccion	
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity(); //la ponemos a uno

	//glOrtho(-1000.0, 1000.0f, -1000.0, 1000.0f, 1.0, 2000.0f); //le ponemos mil para que sea más facil trabajar con los parámetros
																//El uno es para que los planetas estén entre 0 y 1 y el far=2000 para que sea lejos
	//glOrtho(-3000.0, 3000.0f, -3000.0, 3000.0f, 1.0, 6000.0f); 

	// Definir la proyección
	gluPerspective(45.0, (float)W_WIdTH / (float)W_HEIGHT, 1.0, 10000.0);

	gluLookAt(((float)DISTANCIA * sin(alpha) * cos(beta)), ((float)DISTANCIA * sin(beta)), ((float)DISTANCIA * cos(alpha) * cos(beta)),
		0, 0, 0,
		0, 1, 0);
}




void myTelescopio(objeto origen, objeto destino) {
	
	glMatrixMode(GL_PROJECTION);//Configuracion de la matriz de proyeccion
	
	glLoadIdentity();//La ponemos a uno

	//gluPerspective(45.0f, 1, 1.0, 2000.0);
	gluPerspective(45.0, (float)W_WIdTH / (float)W_HEIGHT, 1.0, 10000.0);

	if (origen.satelite == TRUE) { //Si el origen es un satélite
		gluLookAt(origen.distancia * cos(origen.angulo_trans * CR) + destino.distancia * cos(destino.angulo_trans * CR),
			0, 
			origen.distancia * sin(origen.angulo_trans * CR) + destino.distancia * sin(destino.angulo_trans * CR),
			destino.distancia * cos(destino.angulo_trans * CR),0,destino.distancia * sin(destino.angulo_trans * CR),
			0, 1, 0);
	}
	else if (destino.satelite == TRUE) { //Si el destino es un satélite
		gluLookAt(origen.distancia * cos(origen.angulo_trans * CR), 0, origen.distancia * sin(origen.angulo_trans * CR),
			destino.distancia * cos(destino.angulo_trans * CR) + origen.distancia * cos(origen.angulo_trans * CR),
			0,
			destino.distancia * sin(destino.angulo_trans * CR)+ origen.distancia * sin(origen.angulo_trans * CR),
			0, 1, 0);
	}
	else { //Si no es un satélite
		gluLookAt(origen.distancia * cos(origen.angulo_trans * CR), 0, origen.distancia * sin(origen.angulo_trans * CR),
		destino.distancia * cos(destino.angulo_trans * CR), 0, destino.distancia * sin(destino.angulo_trans * CR), 
		0, 1, 0);
	}
	

}

void mirarPlaneta(objeto planeta) {

	glMatrixMode(GL_PROJECTION);//Configuracion de la matriz de proyeccion

	glLoadIdentity();//La ponemos a uno

	gluPerspective(45.0, (float)W_WIdTH / (float)W_HEIGHT, 1.0, 10000.0);

	gluLookAt(planeta.distancia * cos(planeta.angulo_trans * CR)+ 400,100, planeta.distancia * sin(planeta.angulo_trans * CR)+ 400,
		planeta.distancia * cos(planeta.angulo_trans * CR), 0, planeta.distancia * sin(planeta.angulo_trans * CR),
		0, 1, 0);
}

void myEjes() {

	glColor3f(0.0, 0.0, 1.0);
	glBegin(GL_LINES);
	glVertex3f(0.0, 0.0, 0.0);
	glVertex3f(100, 0.0, 0.0);
	glEnd();


	glColor3f(1.0, 0.0, 0.0);
	glBegin(GL_LINES);
	glVertex3f(0.0, 0.0, 0.0);
	glVertex3f(0.0, 100, 0.0);
	glEnd();
	

	glColor3f(0.0, 1.0, 0.0);
	glBegin(GL_LINES);
	glVertex3f(0.0, 0.0, 0.0);
	glVertex3f(0.0, 0.0, 100);
	glEnd();

	glColor3f(1.0, 1.0, 1.0);
	glBegin(GL_LINES);
	glVertex3f(0.0, 0.0, 0.0);
	glVertex3f(.35, .35, .35);
	glEnd();

}

void myTeclado(unsigned char tras, int x, int y)
{
	switch (tras) {
	case 'o':
		Orbitas = !Orbitas;
		break;
	case 'l':
		if (luzEncendida) {
			glDisable(GL_LIGHTING);
		}
		else {
			glEnable(GL_LIGHTING);
		}
		luzEncendida = !luzEncendida;
		break;

	case 'c':
		break;
	case 'r':
		break;
	case 'p':
		break;

	default:
		break;
	}

	glutPostRedisplay(); // Redibuja si se modificó algo
}


void myTeclasespeciales(int cursor, int x, int y)
{
	switch (cursor)
	{
		//Traslaciones:
	case GLUT_KEY_F1:
		break;
	case GLUT_KEY_F2:

		break;
	case GLUT_KEY_F3:

		break;
	case GLUT_KEY_F4:
		break;
	case GLUT_KEY_F5:

		break;
	case GLUT_KEY_F6:

		break;
		//Giros:
	case GLUT_KEY_UP:
		beta += INCREMENTO;
		break;
	case GLUT_KEY_DOWN:
		beta -= INCREMENTO;
		break;
	case GLUT_KEY_RIGHT:
		alpha += INCREMENTO;
		break;
	case GLUT_KEY_LEFT:
		alpha -= INCREMENTO;
		break;
	default:
		break;
	}

	if (alpha >= PI * 2.0 && alpha <= 0) alpha = 0;
	if (beta >= PI * 2.0 && beta <= 0) beta = 0; //hay que repasarlo para evitar el salto!!!!


	glutPostRedisplay();  // Se se modificou algo se redibuja
}
