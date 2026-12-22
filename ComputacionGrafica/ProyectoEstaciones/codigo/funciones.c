#include <windows.h>
#include <glut.h>
#include <gl/gl.h>
#include <gl/glu.h>
#include <math.h>
#include <stdio.h>
#include "defini.h"

#define INCREMENTO .01
#define DISTANCIA 100
#define PI 3.1416

float alpha = 0.35;
float beta = 0.78;


void myCamara()
{
	//Configuracion de la matriz de proyeccion	
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity(); //la ponemos a uno

	gluPerspective(45.0, 1.0, 1.0, 200.0);

	gluLookAt(((float)DISTANCIA * sin(alpha) * cos(beta)), ((float)DISTANCIA * sin(beta)), ((float)DISTANCIA * cos(alpha) * cos(beta)),
		0, 0, 0,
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
	case 'o': //Otoño
		otonho = TRUE;
		primavera = FALSE;
		verano = FALSE;
		invierno = FALSE;
		break;
	case 'p': //Primavera
		otonho = FALSE;
		primavera = TRUE;
		verano = FALSE;
		invierno = FALSE;
		break;
	case 'v': //Verano
		otonho = FALSE;
		primavera = FALSE;
		verano = TRUE;
		invierno = FALSE;
		break;
	case 'i': //Invierno
		otonho = FALSE;
		primavera = FALSE;
		verano = FALSE;
		invierno = TRUE;
		break;
	default:
		break;
	}

	glutPostRedisplay(); // Redibuja si se modific� algo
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
