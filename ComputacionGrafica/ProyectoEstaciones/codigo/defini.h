typedef struct
{
	float x;
	float y;
	float z;	
}punto;

typedef struct
{
	float x;
	float y;
	float z;
}vector;

//Estructura para definir un objeto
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

//Estructura para definir la estación
typedef struct {
	float color_luz_difusa1, color_luz_difusa2, color_luz_difusa3;
	float color_luz_ambiente1, color_luz_ambiente2, color_luz_ambiente3;
	float color_luz_especular1, color_luz_especular2, color_luz_especular3;
} Estacion;


#define CR 0.0175 //constante de conversion de grados a radianes
#define MYTIEMPO 41 //para que vaya m�s r�pido o m�s despacio
#define TELE 0

extern const int W_WIdTH;
extern const int W_HEIGHT;

//Booleanos para controlar qué estación es
extern boolean otonho;
extern boolean primavera;
extern boolean verano;
extern boolean invierno;

//Funciones que uso en los ficheros
void myCamara();
void myTeclado(unsigned char trans, int x, int y);
void myTeclasespeciales(int cursor, int x, int y);
void myEjes();
int myEsfera();
int myCuadradoXZ();
int myCilindro();
int DrawHoja();