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

//defino el objeto generico, está dotado de velocidad y aceleración lineal y angular
typedef struct //planetas
{
	float distancia; //distancia a su padre P.E.:en el Sol es 0 en los otros la distancia al Sol
	float velocidad_trans;	//velocidad a la que gira alrededor de su padre
	float angulo_trans; //angulo girado
	float velocidad_rot; //velocidad de rotacion alrededor de si mismo
	float angulo_rot; 
	int tamano; 
	int listarender; //lista de geometría
	float color[3]; //color del objeto
	boolean satelite; //si es un satelite de la tierra
	int text; // índice de la textura: se inicializa a 0
	char* n_text;
}objeto;

#define CR 0.0175 //constante de conversion de grados a radianes
#define MYTIEMPO 41 //para que vaya más rápido o más despacio
#define TELE 0


extern boolean Orbitas;
extern boolean luzEncendida;
extern const int W_WIdTH;
extern const int W_HEIGHT;

//Funciones que uso en los ficheros
void myCamara();
void myTeclado(unsigned char trans, int x, int y);
void myTeclasespeciales(int cursor, int x, int y);
void myEjes();
void myTelescopio(objeto origen, objeto destino);
int myEsfera();