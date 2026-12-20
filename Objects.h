
/***************************************************************************************

    CarGL (Objects.h)

    Grado en Ingeniería Multimedia.
    Práctica de Gráficos por Computador.
    OpenGL con Shaders.
  --------------------------------------------------------------------------------------

    2012 - 2022 (C) Juan Antonio Puchol García (puchol@dccia.ua.es)

****************************************************************************************/

//---------------------------------------------------------------------------
#ifndef ObjectsH
#define ObjectsH
//---------------------------------------------------------------------------

#define GLEW_STATIC

#include "Shader.h"
#include "Program.h"

#include <vector>
#include <GL/glui.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

// Identificadores internos de los objetos y el coche
#define CARRETERA_ID    10
#define EDIFICIO_ID     20
#define PAPELERA_ID     21
#define PALMERA_ID      22
#define PISO_ID         23
#define PARQUE_ID       24
#define FUENTE_ID       25
#define FAROLA_ID       26
#define BANCO_ID        27
#define CALLES_ID       28
#define COCHE_ID	    500


// IDs para los callbacks de TGui
#define ENABLE_ID            300
#define DISABLE_ID           301

#define RESET_ID             400

#define SEL_ID               500
#define CAMARA_ID            501
#define VISTA_ID             502

enum Sombreado { GOURAUD, PLANO, PHONG, CEL, CONTORNO };
enum Camara { LIBRE, AEREA, SEGUIMIENTO };
enum Vista {
    FRONTAL, ANGULAR_HORIZONTAL, ANGULAR_ELEVADA,
    PLANTA, ALZADO, PERFIL, ISOMETRICA, DIMETRICA, TRIMETRICA,
    CABALLERA, CABINET, OBLICUA_GENERAL
};

// Datos del formato 3DS (x, y, z, A, B, C, u, v)
#define POSITION_COMPONENT_COUNT    3
#define NORMAL_COMPONENT_COUNT      3
#define UV_COMPONENT_COUNT          2
// Cálculo del stride (3+3+2)*4 = 8*4 = 32
#define STRIDE                      32

// Nombre de los attributes
#define A_POSITION  "a_Position"
#define A_NORMAL    "a_Normal"

// Nombre de los uniforms
#define U_PROJECTIONMATRIX      "u_ProjectionMatrix"
#define U_MVMATRIX              "u_MVMatrix"
#define U_INV_VISTA             "u_InvVista"
#define U_COLOR                 "u_Color"
#define U_LUCES                 "u_Luces[0]"
#define U_AMBIENTE              "u_Ambiente"
#define U_REFERENCIA            "u_Referencia"
#define U_SOMBREADO             "u_Sombreado"
#define U_MATERIAL              "u_Material"
#define U_BORDE                 "u_Borde"

//************************************************************** Clase TPrimtiva

class TPrimitiva
{
public: // Atributos de la clase
		int ID;				    // DisplayLists del objeto
		int tipo;               // Tipo de Objeto
		float tx,ty,tz; 	    // Posición del objeto
		float sx,sy,sz; 	    // Escalado del objeto
		float rx,ry,rz;     	// Rotación del objeto
        float volante;          // Dirección central en grados
        float direccion[4], rodadura[4];  // Radianes por rueda
		float colores[2][4];    // Color RGB y canal Alfa

		float   *modelo0;        // modelo a representar
		int     num_vertices0;   // número de vértices

        float   *modelo1;        // modelo a representar
		int     num_vertices1;   // número de vértices
        GLuint  bufferCiudad;

public: // Métodos
 		TPrimitiva(int DL, int tipo);
        void Conducir(float dt, int marcha, int giro);
        glm::mat4 MatrizCoche() const;
        void __fastcall Render(int seleccion, bool reflejo=false);
};

//************************************************************** Clase TEscena

class TEscena
{
public: // Atributos de la clase
		int   	seleccion;   	// Objeto seleccionado, 0=ninguno
        int     num_cars;       // Número de coches

        TPrimitiva  *cars[10];
        std::vector<TPrimitiva*> objects;

        // Handles de los attributes y uniforms
        int aPositionLocation;
        int aNormalLocation, aUVLocation;
        int uProjectionMatrixLocation;
        int uMVMatrixLocation;
		int uInvVistaLocation;
		int uColorLocation;
		int uLucesLocation, uAmbienteLocation;
        int uReferenciaLocation, uSombreadoLocation, uMaterialLocation, uBordeLocation;
        int uUsarTexturaLocation;
        GLuint texturaParque, texturaFachada, texturaAsfalto;

		glm::mat4 projectionMatrix; // Almacena la matriz de proyección
        glm::mat4 viewMatrix;       // Almacena la matriz de la vista (cámara)

		Program  *shaderProgram;    // Almacena el programa de OpenGL (ShaderProgram)

        glm::vec4 luces[3];  // XYZ en la escena e intensidad en W
        int encendida[3];
        float ambiente;

        GLfloat mat_ambient[4];
        GLfloat mat_diffuse[4];
        GLfloat mat_specular[4];
        GLfloat mat_shininess[1];

        float   xy_aspect;
        int     last_x, last_y;
        int     clicX, clicY, estiloComic, texturas;

        // live variables usadas por GLUI en TGui
        int     modoDibujo, caraFrontal, sombreado;
        int     z_buffer;
        int     culling;

        int     show_car;
        int     show_wheels;
        int     show_road;

        int     camara, vista, mostrarReferencia;
        float   anguloOblicua, reduccionOblicua;
        GLfloat view_position[3];
        GLfloat view_rotate[16];
        float   scale;
        float   view_scale_z;

public: // Métodos
		TEscena();

        void __fastcall InitGL();
        void ActualizarCamara();
        void RenderReferencia();
		void __fastcall Render();
		void __fastcall RenderCars(bool reflejo=false);
		void __fastcall RenderObjects(bool reflejo=false);

		void __fastcall AddCar(TPrimitiva *car);
		void __fastcall AddObject(TPrimitiva *object);
        void __fastcall CrearEscenario();

		TPrimitiva __fastcall *GetCar(int id);

		void __fastcall Pick3D(int mouse_x, int mouse_y);


};

//************************************************************** Clase TGui

class TGui
{
public:
        int             window_id;

        // live variables usadas por GLUI
        int             sel;
        int             enable_panel2;

        GLUI            *glui, *glui2;
        GLUI_Spinner    *angulo, *reduccion;
        GLUI_RadioGroup *radio;
        GLUI_Panel      *obj_panel;
        GLUI_Rotation   *view_rot;

public:
        TGui();
        void __fastcall Init(int main_window);
        void __fastcall ControlCallback(int control);
        void __fastcall Idle( void );
        void __fastcall Reshape( int x, int y  );
        void __fastcall Motion( int x, int y  );
        void __fastcall Mouse(int button, int button_state, int x, int y );

private:
        void ActualizarControlesVista();
        int botonVista;
        int modificadoresVista;
        bool movioVista;
};

//************************************************************** Variables de clase

extern TEscena  escena;
extern TGui     gui;

#endif
