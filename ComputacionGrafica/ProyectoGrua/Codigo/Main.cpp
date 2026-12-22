#include <glad.h>
#include <glfw3.h>
#include <iostream>

#include "lecturaShader_0_9.h"
#include "esfera.h"
#include <stdio.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"


#define GL_PI 3.14159265359f
#define RADIO .5
#define GradosToRadianes 0.0175

unsigned int camara = 1; //Definimos el modo de cámara,  1: Libre, 2: Primera persona, 3: Tercera persona

void processInput(GLFWwindow* window);


// settings
const unsigned int SCR_WIDTH = 1500;
const unsigned int SCR_HEIGHT = 1500;

extern GLuint setShaders(const char* nVertx, const char* nFrag);
GLuint shaderProgram;


typedef struct {
	float px, py, pz; //Posicion
	float angulo_trans;
	float velocidad;
	float sx, sy, sz; //Escala
	unsigned int vao;
	float color[3];
	int base;
	float altura[3];
	int textura;
	int numVertices;
} objeto; //Estructura para la grua

//Creamos las partes principales de la grua
objeto base = { 0, 1.5, 0.5, 0,0, 10,2 ,4, 0 , {1.0, 0.0, 0.5}, 1, {0.0, 1.0, 0.0},0,36 };
objeto cabina = { 5.0, 1.0, 0, 0, 0, 3.0f, 3.0f, 4.0f, 0,  {1, 0, 1} ,0, {1.0, 0.0, 0.0},0,36 };
objeto articulacion = { -.4, 0.4, 0, 35, 0, 1.0, 1.0, 1.0, 0 , {0, 1, 1} ,2, {0.0, 0.0, 1.0},0 ,1080};
objeto brazo = { 0.0, 3, 0, 0, 0, .5, 6.0, .5,0, {0, 1, 1},0 ,{0.0, 0.0, 1.0},0,36 };

objeto* partes[] = { &base, &cabina, &articulacion, &brazo };//creo array de partes de la grua

int texturaArbol; //Para la hierba

int luzActiva = 1; // empieza con la luz encendida
bool teclaPresionada = false; //Variable para saber si la tecla fue presionada


unsigned int VAO;
unsigned int VAOCuadradoXZ;
unsigned int VAOCubo;
unsigned int VAO_esfera;
unsigned int VAOArbol;

float velocidad = 0;
float ang_giro = 0;

double lastTime = glfwGetTime(); //Tiempo actual
double currentTime;
double lapsoTime;
int nbFrames = 0;

GLfloat angleWheel = 0.0f;



//Mide los frames por segundo
void tiempo() {
	static float unSegundo = 0;
	currentTime = glfwGetTime();
	nbFrames++;
	lapsoTime = currentTime - lastTime;
	unSegundo = unSegundo + lapsoTime;
	if (unSegundo >= 1.0) {
		printf("%f frame/s\n", double(nbFrames));
		nbFrames = 0;
		unSegundo = 0;
	}
	lastTime = currentTime;
}

//Funcion para mover el coche
void movimiento() {
	base.px = base.px + base.velocidad * sin(base.angulo_trans * GradosToRadianes) * lapsoTime; //Movimiento en x
	base.pz = base.pz + base.velocidad * cos(base.angulo_trans * GradosToRadianes) * lapsoTime; //Movimiento en z

	angleWheel += base.velocidad; //Rotacion de las ruedas
	if (angleWheel > 360) angleWheel -= 360;
}

//Carga la textura de la imagen
int myCargaTextura(const char* nome) {
	GLuint textura;

	glGenTextures(1, &textura);
	glBindTexture(GL_TEXTURE_2D, textura);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	int width, height, nrChannels;
	
	unsigned char* data = stbi_load(nome, &width, &height, &nrChannels, 0);


	if (data) {
		if (nrChannels == 3) {
			glPixelStorei(GL_UNPACK_ALIGNMENT, 1);  // asegura que no se rompa si el ancho de la textura no es múltiplo de 4
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
		}
		if (nrChannels == 4) {
			glPixelStorei(GL_UNPACK_ALIGNMENT, 1); // asegura que no se rompa si el ancho de la textura no es múltiplo de 4
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
		}
	}
	else {
		printf("Error al cargar la textura\n");
	}
	stbi_image_free(data);
	stbi_set_flip_vertically_on_load(1); //Invertir la textura

	return (textura);
}

void dibujaEjes() {
	unsigned int VBO, EBO;

	float vertices[] = { //Posiciones, colores y normales
		0.0f, 0.0f, 0.0f,	1.0f, 1.0f, 1.0f,
		.5f, 0.0f, 0.0f,	1.0f, 0.0f, 0.0f,
		0.0f, .5f, 0.0f,	0.0f, 1.0f, 0.0f,
		0.0f, .5f, 0.0f,	0.0f, 0.0f, 1.0f,
		.5f, .5f, .5f,		1.0f, 1.0f, 1.0f
	};

	unsigned int indices[] = {
		0, 1, 
		0, 2, 
		0, 3, 
		0, 4
	};

	//Generamos el VAO, el VBO y el EBO
	glGenVertexArrays(1, &VAO);
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);

	glBindVertexArray(VAO); //Enlazamos el VAO para que esté activo

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW); //Indicamos donde están los vértices

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

	
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0); //Indico el formato en el que los vértices se encuentran en el array
	glEnableVertexAttribArray(0); //Habilito el atributo 0


	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);


	glBindBuffer(GL_ARRAY_BUFFER, 0); //Desenlazamos el buffer

	glBindVertexArray(0); //Desenlazamos el VAO
	//Borramos los buffers
	glDeleteBuffers(1, &VBO);
	glDeleteBuffers(1, &EBO);
}

void CuadradoXZ() { //Plano para dibujar el suelo
	unsigned int VBO, EBO;

	float vertices[] = { //posicion en solo en "x" y "z"
		// Posiciones, colores, normales y coordenadas textura (u,v)
		-.5f, 0.0f, .5f,		0.0, 1.0, 0.0,		0.0f, 1.0f, 0.0f,	0,0,	
		.5f, 0.0f, .5f,			0.0, 1.0, 0.0,		0.0f, 1.0f, 0.0f,	10,0,	
		.5f, 0.0f, -0.5f,		0.0, 1.0, 0.0,		0.0f, 1.0f, 0.0f,	10,10,	

		-.5f, 0.0f, .5f,		0.0, 1.0, 0.0,		0.0f, 1.0f, 0.0f,	10,10,	
		.5f, 0.0f, -0.5f,		0.0, 1.0, 0.0,		0.0f, 1.0f, 0.0f,	0,10,	
		-.5f, 0.0f, -0.5f,		0.0, 1.0, 0.0,		0.0f, 1.0f, 0.0f,	0,0	
	};

	glGenVertexArrays(1, &VAOCuadradoXZ);
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);

	glBindVertexArray(VAOCuadradoXZ);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)0); //Posicion
	glEnableVertexAttribArray(0);

	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(3 * sizeof(float))); //Color
	glEnableVertexAttribArray(1);

	glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(6 * sizeof(float))); //Normal
	glEnableVertexAttribArray(2);

	glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(9 * sizeof(float))); //Coordenadas de textura
	glEnableVertexAttribArray(3);

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
	glDeleteBuffers(1, &VBO);
	glDeleteBuffers(1, &EBO);
}

void dibujaCubo() { //Cubo para las partes de la grua
	unsigned int VBO, EBO;

	float vertices[] = {
		// posición           // color         // normal         // texCoord (UV)
		// Cara frontal
		-0.5f, -0.5f,  0.5f,   1, 0, 0,         0, 0, 1,         0.0f, 0.0f,
		 0.5f, -0.5f,  0.5f,   1, 0, 0,         0, 0, 1,         1.0f, 0.0f,
		 0.5f,  0.5f,  0.5f,   1, 0, 0,         0, 0, 1,         1.0f, 1.0f,
		 0.5f,  0.5f,  0.5f,   1, 0, 0,         0, 0, 1,         1.0f, 1.0f,
		-0.5f,  0.5f,  0.5f,   1, 0, 0,         0, 0, 1,         0.0f, 1.0f,
		-0.5f, -0.5f,  0.5f,   1, 0, 0,         0, 0, 1,         0.0f, 0.0f,

		// Cara trasera
		-0.5f, -0.5f, -0.5f,   1, 0, 0,         0, 0, -1,        0.0f, 0.0f,
		 0.5f,  0.5f, -0.5f,   1, 0, 0,         0, 0, -1,        1.0f, 1.0f,
		 0.5f, -0.5f, -0.5f,   1, 0, 0,         0, 0, -1,        1.0f, 0.0f,
		 0.5f,  0.5f, -0.5f,   1, 0, 0,         0, 0, -1,        1.0f, 1.0f,
		-0.5f, -0.5f, -0.5f,   1, 0, 0,         0, 0, -1,        0.0f, 0.0f,
		-0.5f,  0.5f, -0.5f,   1, 0, 0,         0, 0, -1,        0.0f, 1.0f,

		// Cara izquierda
		-0.5f,  0.5f, -0.5f,   1, 0, 0,        -1, 0, 0,         1.0f, 0.0f,
		-0.5f, -0.5f,  0.5f,   1, 0, 0,        -1, 0, 0,         0.0f, 1.0f,
		-0.5f,  0.5f,  0.5f,   1, 0, 0,        -1, 0, 0,         1.0f, 1.0f,
		-0.5f, -0.5f,  0.5f,   1, 0, 0,        -1, 0, 0,         0.0f, 1.0f,
		-0.5f,  0.5f, -0.5f,   1, 0, 0,        -1, 0, 0,         1.0f, 0.0f,
		-0.5f, -0.5f, -0.5f,   1, 0, 0,        -1, 0, 0,         0.0f, 0.0f,

		// Cara derecha
		 0.5f,  0.5f, -0.5f,   1, 0, 0,         1, 0, 0,         1.0f, 0.0f,
		 0.5f,  0.5f,  0.5f,   1, 0, 0,         1, 0, 0,         1.0f, 1.0f,
		 0.5f, -0.5f,  0.5f,   1, 0, 0,         1, 0, 0,         0.0f, 1.0f,
		 0.5f, -0.5f,  0.5f,   1, 0, 0,         1, 0, 0,         0.0f, 1.0f,
		 0.5f, -0.5f, -0.5f,   1, 0, 0,         1, 0, 0,         0.0f, 0.0f,
		 0.5f,  0.5f, -0.5f,   1, 0, 0,         1, 0, 0,         1.0f, 0.0f,

		 // Cara inferior
		 -0.5f, -0.5f,  0.5f,   1, 0, 0,         0, -1, 0,        0.0f, 1.0f,
		  0.5f, -0.5f, -0.5f,   1, 0, 0,         0, -1, 0,        1.0f, 0.0f,
		  0.5f, -0.5f,  0.5f,   1, 0, 0,         0, -1, 0,        1.0f, 1.0f,
		  0.5f, -0.5f, -0.5f,   1, 0, 0,         0, -1, 0,        1.0f, 0.0f,
		 -0.5f, -0.5f,  0.5f,   1, 0, 0,         0, -1, 0,        0.0f, 1.0f,
		 -0.5f, -0.5f, -0.5f,   1, 0, 0,         0, -1, 0,        0.0f, 0.0f,

		 // Cara superior
		 -0.5f,  0.5f,  0.5f,   1, 0, 0,         0, 1, 0,         0.0f, 1.0f,
		  0.5f,  0.5f,  0.5f,   1, 0, 0,         0, 1, 0,         1.0f, 1.0f,
		  0.5f,  0.5f, -0.5f,   1, 0, 0,         0, 1, 0,         1.0f, 0.0f,
		  0.5f,  0.5f, -0.5f,   1, 0, 0,         0, 1, 0,         1.0f, 0.0f,
		 -0.5f,  0.5f, -0.5f,   1, 0, 0,         0, 1, 0,         0.0f, 0.0f,
		 -0.5f,  0.5f,  0.5f,   1, 0, 0,         0, 1, 0,         0.0f, 1.0f,
	};

	glGenVertexArrays(1, &VAOCubo);
	glGenBuffers(1, &VBO);

	glBindVertexArray(VAOCubo);
	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	// Posición
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);

	// Color
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(1);

	// Normal
	glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(6 * sizeof(float)));
	glEnableVertexAttribArray(2);

	// Coordenadas de textura
	glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(9 * sizeof(float)));
	glEnableVertexAttribArray(3);

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
}



void dibuja_esfera() { //esfera para la articulación
	unsigned int VBO;
	glGenVertexArrays(1, &VAO_esfera);
	glGenBuffers(1, &VBO);

	glBindVertexArray(VAO_esfera);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices_esfera), vertices_esfera, GL_STATIC_DRAW);

	// Normales
	glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(2);

	// TexCoords
	glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
	glEnableVertexAttribArray(3);

	// Posición
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(5 * sizeof(float)));
	glEnableVertexAttribArray(0);

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
}


#define DISTANCIA 50 //Distancia de la camara
float alpha = 0.35;
float beta = 0.78;

void openGLInit() {
	glClearDepth(1.0f); //Valor z-buffer
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);  //valor limpieza buffer color
	glEnable(GL_DEPTH_TEST); // z-buffer
	glEnable(GL_CULL_FACE); //ocultacion caras back
	glCullFace(GL_BACK); //ocultacion caras back
}

void myCamara() {
	//Proyeccion matriz
	glm::mat4 projection;
	projection = glm::mat4();
	unsigned int projectionLoc = glGetUniformLocation(shaderProgram, "projection");	//Localizacion de la matriz de proyeccion
	projection = glm::perspective(glm::radians(45.0f), (float)SCR_WIDTH / (float)SCR_HEIGHT, 1.0f, 200.0f);
	//projection = glm::ortho(10.0f, 10.0f, -10.0f, 10.0f, -.1f, 20.0f);
	glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection)); //Envio la matriz de proyeccion al shader

	//Vista matriz
	glm::mat4 view;
	view = glm::mat4();
	unsigned int viewLoc = glGetUniformLocation(shaderProgram, "view"); //Localizacion de la matriz de vista
	view = glm::lookAt(glm::vec3((float)DISTANCIA * (float)sin(alpha) * cos(beta), (float)DISTANCIA * (float)sin(beta), ((float)DISTANCIA * cos(alpha) * cos(beta))), 
			glm::vec3(0.0f, 0.0f, 0.0f), 
			glm::vec3(0.0, 1.0, 0.0));
	glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view)); //Envio la matriz de vista al shader

}

void myPrimeraPersona(objeto coche) {
	//Proyeccion matriz
	glm::mat4 projection;
	projection = glm::mat4();
	unsigned int projectionLoc = glGetUniformLocation(shaderProgram, "projection");
	projection = glm::perspective(glm::radians(45.0f), (float)SCR_WIDTH / (float)SCR_HEIGHT, 1.0f, 200.0f);
	glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));


	//Vista matriz
	glm::mat4 view;
	view = glm::mat4();
	unsigned int viewLoc = glGetUniformLocation(shaderProgram, "view");
	view = glm::lookAt(glm::vec3(coche.px, coche.py + 10, coche.pz), 
			glm::vec3(coche.px + 10 * sin(coche.angulo_trans * GradosToRadianes), 10, coche.pz + cos(coche.angulo_trans * GradosToRadianes)), 
			glm::vec3(0.0, 1.0, 0.0));
	glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
}

void myTerceraPersona(objeto coche) {
	//Proyeccion matriz
	glm::mat4 projection;
	projection = glm::mat4();
	unsigned int projectionLoc = glGetUniformLocation(shaderProgram, "projection");
	projection = glm::perspective(glm::radians(45.0f), (float)SCR_WIDTH / (float)SCR_HEIGHT, 1.0f, 200.0f);
	glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));

	//Vista matriz
	glm::mat4 view;
	view = glm::mat4();
	unsigned int viewLoc = glGetUniformLocation(shaderProgram, "view");
	view = glm::lookAt(glm::vec3(coche.px - 20 * sin(coche.angulo_trans * GradosToRadianes),coche.py + 10,coche.pz - 20 * cos(coche.angulo_trans * GradosToRadianes)),
			glm::vec3(coche.px + sin(coche.angulo_trans * GradosToRadianes),coche.py + 10,coche.pz + cos(coche.angulo_trans * GradosToRadianes)),
			glm::vec3(0.0, 1.0, 0.0));
	glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
}

void drawWheel() { //Dibuja la rueda
	glBindTexture(GL_TEXTURE_2D, myCargaTextura("ruedas.jpg")); 
		glBindVertexArray(VAOCubo);
		glDrawArrays(GL_TRIANGLES, 0, 36);
	glBindTexture(GL_TEXTURE_2D, 0);
}

void drawRuedas() {
	glm::mat4 transform; // Matriz de transformación
	glm::mat4 stack; // Guardar la transformación actual
	unsigned int transformLoc = glGetUniformLocation(shaderProgram, "model");
	unsigned int colorLoc = glGetUniformLocation(shaderProgram, "Color"); 

	glUniform3fv(colorLoc, 1, glm::value_ptr(glm::vec3(0.0, 0.0, 0.0)));

	transform = glm::mat4();
	transform = glm::translate(transform, glm::vec3(base.px, base.py, base.pz));
	transform = glm::rotate(transform, glm::radians(base.angulo_trans), glm::vec3(0.0, 1.0, 0.0));

	stack = transform;  // Guardamos la transformación

	// Ajustar rotación de las ruedas en torno al eje X
	float rotacionRuedas = angleWheel * GradosToRadianes;

	glm::vec3 posicionesRuedas[] = {
		glm::vec3(2.5, -.5, 2.0),  // Delantera izquierda
		glm::vec3(2.5, -.5, -2.0), // Trasera izquierda
		glm::vec3(-2.5, -.5, 2.0), // Delantera derecha
		glm::vec3(-2.5, -.5, -2.0) // Trasera derecha
	};

	for (int i = 0; i < 4; i++) {
		transform = stack;
		transform = glm::translate(transform, posicionesRuedas[i]);
		transform = glm::rotate(transform, rotacionRuedas, glm::vec3(1.0, 0.0, 0.0)); // Ahora gira en X
		transform = glm::scale(transform, glm::vec3(1.5, 1.5, 1.5));
		glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(transform));
		drawWheel();
	}
}

void drawSuelo(unsigned int transformLoc, unsigned int colorLoc) { //Dibuja el suelo
	glm::mat4 transform = glm::mat4(1.0f);
	transform = glm::scale(transform, glm::vec3(100, 1, 100));

	glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(transform)); 
	glUniform3fv(colorLoc, 1, glm::value_ptr(glm::vec3(0, 1, 0))); // Verde

	glBindTexture(GL_TEXTURE_2D, myCargaTextura("suelo.jpg")); // Cargar textura
	glBindVertexArray(VAOCuadradoXZ);
	glDrawArrays(GL_TRIANGLES, 0, 6);
	glBindTexture(GL_TEXTURE_2D, 0); // Desvincular textura
}

void initArbol() { //Iniciar los arbustos
	unsigned int VBO, EBO;
	float vertices[] = {
		// Posiciones,			colores,			normales y		coordenadas textura (u,v)
		 -0.5f, -0.5f, 0.0f,	1.0, 1.0, 1.0, 		0.0f, 0.0f, 1.0f,	0, 0,
		 0.5f, -0.5f, 0.0f,		1.0, 1.0, 1.0,		0.0f, 0.0f, 1.0f,	1, 0,
		 0.5f, 0.5f, 0.0f,		1.0, 1.0, 1.0,		0.0f, 0.0f, 1.0f,	1, 1,

		 0.5f, 0.5f, 0.0f,		1.0, 1.0, 0.0,		0.0f, 0.0f, 1.0f,	1, 1,
		 -0.5f, 0.5f, 0.0f,		1.0, 1.0, 1.0,		0.0f, 0.0f, 1.0f,	0, 1,
		 -0.5f, -0.5f, 0.0f,	1.0, 1.0, 1.0,		0.0f, 0.0f, 1.0f,	0, 0
	};
	glGenVertexArrays(1, &VAOArbol);
	glGenBuffers(1, &VBO);
	glGenBuffers(1, &EBO);
	glBindVertexArray(VAOArbol);

	glBindBuffer(GL_ARRAY_BUFFER, VBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)0); //Posicion
	glEnableVertexAttribArray(0);

	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(3 * sizeof(float))); //Color
	glEnableVertexAttribArray(1);

	glVertexAttribPointer(2, 3, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(6 * sizeof(float))); //Normal
	glEnableVertexAttribArray(2);

	glVertexAttribPointer(3, 2, GL_FLOAT, GL_FALSE, 11 * sizeof(float), (void*)(9 * sizeof(float))); //Coordenadas de textura
	glEnableVertexAttribArray(3);

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
	//glDeleteBuffers(1, &VBO);
	//glDeleteBuffers(1, &EBO);
}


//Funcion para dibujar las partes de la grúa
void drawObjeto(objeto objeto, glm::mat4 *stack, glm::mat4 *transform, GLint transformLoc, GLint colorLoc) {
	if (objeto.base == 2) { *transform = *stack; }
	if (objeto.base == 0) { *transform = *stack;}
	*transform = glm::translate(*transform, glm::vec3(objeto.px, objeto.py, objeto.pz));
	if (objeto.base == 1) { *transform = glm::rotate(*transform, glm::radians(objeto.angulo_trans - 90.0f), glm::vec3(objeto.altura[0], objeto.altura[1], objeto.altura[2])); }
	else { *transform = glm::rotate(*transform, glm::radians(objeto.angulo_trans), glm::vec3(objeto.altura[0], objeto.altura[1], objeto.altura[2])); }
	if (objeto.base != 0) { *stack = *transform; }
	*transform = glm::scale(*transform, glm::vec3(objeto.sx, objeto.sy, objeto.sz));

	glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(*transform));
	glUniform3fv(colorLoc, 1, glm::value_ptr(glm::vec3(objeto.color[0], objeto.color[1], objeto.color[2])));

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, objeto.textura);

	glBindVertexArray(objeto.vao);
	glDrawArrays(GL_TRIANGLES, 0, objeto.numVertices);

	glBindTexture(GL_TEXTURE_2D, 0);
}

void drawArboles() { //Dibuja los arboles
	glm::mat4 transform;
	glDisable(GL_CULL_FACE);

	unsigned int transformLoc = glGetUniformLocation(shaderProgram, "model");
	unsigned int colorLoc = glGetUniformLocation(shaderProgram, "Color");

	transform = glm::mat4();
	transform = glm::translate(transform, glm::vec3(10, 3, 10));
	transform = glm::scale(transform, glm::vec3(4, 8, 1));
	glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(transform));
	glUniform3fv(colorLoc, 1, glm::value_ptr(glm::vec3(0.8, 0.8, 0.8)));
	glBindTexture(GL_TEXTURE_2D, texturaArbol);
	glBindVertexArray(VAOArbol);
	glDrawArrays(GL_TRIANGLES, 0, 6);

	transform = glm::mat4();
	transform = glm::translate(transform, glm::vec3(-10, 3, 10));
	transform = glm::scale(transform, glm::vec3(3, 8, 1));
	glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(transform));
	glUniform3fv(colorLoc, 1, glm::value_ptr(glm::vec3(0.8, 0.8, 0.8)));
	glBindVertexArray(VAOArbol);
	glDrawArrays(GL_TRIANGLES, 0, 6);

	transform = glm::mat4();
	transform = glm::translate(transform, glm::vec3(10, 3, -10));
	transform = glm::scale(transform, glm::vec3(4, 8, 1));
	glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(transform));
	glUniform3fv(colorLoc, 1, glm::value_ptr(glm::vec3(0.8, 0.8, 0.8)));
	glBindVertexArray(VAOArbol);
	glDrawArrays(GL_TRIANGLES, 0, 6);

	transform = glm::mat4();
	transform = glm::translate(transform, glm::vec3(-10, 3, -10));
	transform = glm::scale(transform, glm::vec3(4, 8, 1));
	glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(transform));
	glUniform3fv(colorLoc, 1, glm::value_ptr(glm::vec3(0.8, 0.8, 0.8)));
	glBindVertexArray(VAOArbol);
	glDrawArrays(GL_TRIANGLES, 0, 6);

	glBindTexture(GL_TEXTURE_2D, texturaArbol); // Cargar textura

	glEnable(GL_CULL_FACE);

}

//Funcion para iluminar la escena
void iluminacion() {

	if (luzActiva == 1) {

		//Color luz ambiente
		unsigned int lightLoc = glGetUniformLocation(shaderProgram, "lightColor");
		glUniform3f(lightLoc, 0.7f, 0.7f, 0.7f);

		//luz posicion
		unsigned int lightPosLoc = glGetUniformLocation(shaderProgram, "lightPos");
		glUniform3f(lightPosLoc, base.px, base.py, base.pz);

		//luz direccion
		unsigned int lightDirLoc = glGetUniformLocation(shaderProgram, "lightDir");
		glUniform3f(lightDirLoc, sin(base.angulo_trans * GradosToRadianes), 0, cos(base.angulo_trans * GradosToRadianes));

		//luz especular
		unsigned int viewPosLoc = glGetUniformLocation(shaderProgram, "viewPos");  //pos usuario / camara (0,0,10)
		glUniform3f(viewPosLoc, base.px, base.py, base.pz);

	}
}


void Display() {
	glUseProgram(shaderProgram); // Activo el shader

	glm::mat4 transform = glm::mat4(1.0f); // Inicializo la matriz de transformación
	glm::mat4 stack; // Guardar la transformación
	unsigned int transformLoc = glGetUniformLocation(shaderProgram, "model"); //Localización de la matriz de transformación
	unsigned int colorLoc = glGetUniformLocation(shaderProgram, "Color"); //Localización del color

	//Render de la escena
	glClearColor(0.2f, 0.3f, 0.3f, 1.0f); // Borro el buffer de la ventana
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	// Configurar la cámara,   1 = Cámara fija, 2 = Primera persona, 3 = Tercera persona
	switch (camara) {
	case 1: myCamara(); break;
	case 2: myPrimeraPersona(base); break;
	case 3: myTerceraPersona(base); break;
	}

	glUniform1i(glGetUniformLocation(shaderProgram, "luzActiva"), (int)luzActiva); //para activar la luz
	iluminacion();

	// Dibujo de los elementos
	drawSuelo(transformLoc, colorLoc);
	drawArboles();
	
	//Dibujo de la grua  mediante una lista de objetos
	int numPartes = sizeof(partes) / sizeof(partes[0]);
	for (int i = 0; i < numPartes; i++) {
		drawObjeto(*partes[i], &stack, &transform, transformLoc, colorLoc);
	}
	drawRuedas();

	glBindVertexArray(0); // Desvincular VAO
}

int main() {
	//Inicializamos GLFW
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	//Creamos la ventana
	GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Mi grua rosa", NULL, NULL);
	if (window == NULL) {
		std::cout << "Error al crear la ventana" << std::endl;
		glfwTerminate();
		return -1;
	}
	glfwMakeContextCurrent(window);


	//Cargamos GLAD
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		std::cout << "Error al cargar GLAD" << std::endl;
		return -1;
	}
	openGLInit();

	//Cargamos los shaders
	shaderProgram = setShaders("shader.vert", "shader.frag");

	//Configuramos la unidad de textura para el shader
	glUseProgram(shaderProgram);
	glUniform1i(glGetUniformLocation(shaderProgram, "ourTexture"), 0); // unidad GL_TEXTURE0


	//Inicializamos los objetos
	dibujaEjes();
	CuadradoXZ();
	dibuja_esfera();
	dibujaCubo();
	initArbol();

	//Cargamos las texturas
	base.textura = myCargaTextura("base.jpg");
	cabina.textura = myCargaTextura("cabina.jpg");
	articulacion.textura = myCargaTextura("articulacion.jpg");
	brazo.textura = myCargaTextura("brazo.jpg");
	texturaArbol = myCargaTextura("hierba.png");


	// Asiganr VAOs
	base.vao = VAOCubo;
	cabina.vao = VAOCubo;
	articulacion.vao = VAO_esfera;
	brazo.vao = VAOCubo;

	//Lazo ventana mientras no se cierre
	while (!glfwWindowShouldClose(window)) {
		processInput(window);
		tiempo();
		movimiento();
		Display();
		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	glDeleteVertexArrays(1, &VAO);
	glfwTerminate();
	return 0;


}

void processInput(GLFWwindow* window) {

	if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
		glfwSetWindowShouldClose(window, true);
	}

	// Movimiento hacia adelante y atrás con aceleración suave
	if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
		base.velocidad += 0.05f;  // Acelera progresivamente
		if (base.velocidad > 7.0f) base.velocidad = 5.0f; // Velocidad máxima
	}
	else if (glfwGetKey(window, GLFW_KEY_X) == GLFW_PRESS) {
		base.velocidad -= 0.05f;  // Retrocede progresivamente
		if (base.velocidad < -7.0f) base.velocidad = -4.0f; // Velocidad máxima inversa
	}
	else {
		if (base.velocidad > 0) { 
			base.velocidad -= 0.03f;
			if (base.velocidad < 0) base.velocidad = 0;  // Detención completa
		}
		else if (base.velocidad < 0) {
			base.velocidad += 0.03f;
			if (base.velocidad > 0) base.velocidad = 0;  // Detención completa
		}
	}

	// Rotación de la grúa
	if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
		base.angulo_trans -= 0.5f;
	}
	if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
		base.angulo_trans += 0.5f;
	}

	// Movimiento de la articulación de la grúa
	if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) {
		articulacion.angulo_trans += 0.7f;
		if (articulacion.angulo_trans > 70.0f) articulacion.angulo_trans = 70.0f;
	}

	if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) {
		articulacion.angulo_trans -= 0.7f;
		if (articulacion.angulo_trans < -60.0f) articulacion.angulo_trans = -60.0f;
	}

	//Control de la luz
	if (glfwGetKey(window, GLFW_KEY_L) == GLFW_PRESS) {
		if (!teclaPresionada) {
			if (luzActiva == 0) { luzActiva = 1; }
			else { luzActiva = 0; }
			teclaPresionada = true;
		}
	}
	else {
		teclaPresionada = false;
	}

	// Controles de la cámara
	float velocidadCamara = 0.05f;

	if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) {
		alpha -= velocidadCamara;  // Gira a la izquierda
	}
	if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
		alpha += velocidadCamara;  // Gira a la derecha
	}
	if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
		beta += velocidadCamara;  // Sube la cámara 
		if (beta > 1.5f) beta = 1.5f;  // Evita voltear la cámara
	}
	if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
		beta -= velocidadCamara;  // Baja la cámara
		if (beta < -1.5f) beta = -1.5f;
	}

	if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS) camara=1;
	if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS) camara=2;
	if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS) camara=3;

}








