
/****************************************************************************************

    CarGL (Objects.cpp)

    Grado en Ingeniería Multimedia.
    Práctica de Gráficos por Computador.
    OpenGL con Shaders.
  ---------------------------------------------------------------------------------------

    2012 - 2022 (C) Juan Antonio Puchol García (puchol@dccia.ua.es)


*****************************************************************************************/

#include "Objects.h"
#include <cmath>
#include <GL/glui.h>

#include "load3ds.c"

// Variable para inicializar los vectores correpondientes con los valores iniciales
GLfloat light0_ambient_c[4]  = {   0.2f,   0.2f,  0.2f, 1.0f };
GLfloat light0_diffuse_c[4]  = {   0.8f,   0.8f,  0.8f, 1.0f };
GLfloat light0_specular_c[4] = {   1.0f,   1.0f,  1.0f, 1.0f };
GLfloat light0_position_c[4] = {-100.0f, 100.0f, 50.0f, 1.0f };

GLfloat light1_ambient_c[4]  = {   0.2f,   0.2f,  0.2f, 1.0f };
GLfloat light1_diffuse_c[4]  = {   0.8f,   0.8f,  0.8f, 1.0f };
GLfloat light1_specular_c[4] = {   1.0f,   1.0f,  1.0f, 1.0f };
GLfloat light1_position_c[4] = {   0.0f, 100.0f,  0.0f, 1.0f };

GLfloat mat_ambient_c[4]    = { 0.7f, 0.7f, 0.7f, 1.0f };
GLfloat mat_diffuse_c[4]    = { 0.8f, 0.8f, 0.8f, 1.0f };
GLfloat mat_specular_c[4]   = { 1.0f, 1.0f, 1.0f, 1.0f };
GLfloat mat_shininess_c[1] = { 100.0f };

// Matriz de 4x4 = (I)
float view_rotate_c[16] = { 1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1 };
float view_position_c[3] = { 0.0f, 0.0f, 0.0f }; // Desplazamiento respecto a la vista elegida

float coloresc_c[2][4] = { {0.8, 0.5, 0.0, 1.0}, {0.5, 0.5, 0.5, 1.0}}; // Color del coche
float coloresr_c[2][4] = { {0.3, 0.3, 0.3, 1.0}, {1.0, 1.0, 1.0, 1.0}}; // Color de la carretera

//************************************************************** Variables de clase

TEscena escena;
TGui    gui;

namespace {
const float baseCiudad = -3.2728481f;
const float superficieCiudad = -3.0973783f - baseCiudad;
const float pasoManzana = 34.995308f;
const float distanciaEjes = 4.24f;

// Dirección desde el centro hacia el observador en coordenadas globales.
// El orden coincide con el enum Vista y con el desplegable de GLUI.
struct VistaGlobal {
    const char *nombre;
    glm::vec3 desde;
};

const VistaGlobal vistas[] = {
    {"Frontal (1 PF)",           glm::vec3(0, 0, 1)},
    {"Angular horiz. (2 PF)",    glm::vec3(1, 0, 1.5f)},
    {"Angular elevada (3 PF)",   glm::vec3(1, 1.2f, 1.4f)},
    {"Planta",                   glm::vec3(0, 1, 0)},
    {"Alzado",                   glm::vec3(0, 0, 1)},
    {"Perfil",                   glm::vec3(1, 0, 0)},
    {"Isometrica",               glm::vec3(1, 1, 1)},
    {"Dimetrica",                glm::vec3(1, 0.5f, 1)},
    {"Trimetrica",               glm::vec3(1, 1.5f, 2.5f)},
    {"Caballera",                glm::vec3(0, 0, 1)},
    {"Cabinet",                  glm::vec3(0, 0, 1)},
    {"Oblicua general",          glm::vec3(0, 0, 1)}
};

struct ModeloCiudad {
    int tipo;
    char ruta[48];
    float color[4];
    float origenX, origenY, origenZ, escala;
    GLuint buffer;
    int vertices;
};

// Orígenes de los modelos exportados y escala de la farola en la escena.
ModeloCiudad modelosCiudad[] = {
    {PAPELERA_ID, "../../Modelos/papelera.3ds",  {0.36f, 0.40f, 0.36f, 1.0f},  -8.014971f, baseCiudad, -12.502423f, 1.0f,       0, -1},
    {PALMERA_ID,  "../../Modelos/palmera.3ds",   {0.28f, 0.57f, 0.20f, 1.0f}, -48.095963f, baseCiudad,  26.406574f, 1.0f,       0, -1},
    {PISO_ID,     "../../Modelos/piso.3ds",      {0.72f, 0.67f, 0.57f, 1.0f}, -69.990593f, baseCiudad,  34.995308f, 1.0f,       0, -1},
    {PARQUE_ID,   "../../Modelos/parque.3ds",    {0.30f, 0.53f, 0.22f, 1.0f}, -34.995308f, baseCiudad,  34.995308f, 1.0f,       0, -1},
    {FUENTE_ID,   "../../Modelos/fuente.3ds",    {0.60f, 0.72f, 0.75f, 1.0f}, -34.771545f, baseCiudad,  34.976818f, 1.0f,       0, -1},
    {FAROLA_ID,   "../../Modelos/farola.3ds",    {0.55f, 0.57f, 0.59f, 1.0f},   0.0f,      33.857029f,   0.0f,      0.1544182f, 0, -1},
    {BANCO_ID,    "../../Modelos/banco.3ds",     {0.57f, 0.34f, 0.18f, 1.0f}, -24.665136f, baseCiudad,  31.670235f, 1.0f,       0, -1},
    {CALLES_ID,   "../../Modelos/carretera.3ds", {0.31f, 0.33f, 0.36f, 1.0f}, -69.990593f, baseCiudad,   0.0f,      1.0f,       0, -1},
};

struct PosicionMobiliario {
    int tipo;
    float x, z, giro;
};

// Coordenadas relativas al centro de una manzana, tomadas de la exportación.
const PosicionMobiliario mobiliario[] = {
    {PALMERA_ID,  12.7622f,   8.3562f,   0},
    {PALMERA_ID,  12.7622f,  -8.5983f,   0},
    {PALMERA_ID, -13.1007f,  -8.5887f,   0},
    {PALMERA_ID, -13.0914f,   8.3562f,   0},
    {PALMERA_ID,  -8.5525f, -13.1369f,   0},
    {PALMERA_ID,   8.3983f, -13.1369f,   0},
    {PALMERA_ID,   8.3983f,  12.9043f,   0},
    {PALMERA_ID,  -8.5433f,  12.9043f,   0},
    {BANCO_ID,   -10.2654f,  -3.3179f, 180},
    {BANCO_ID,    10.3302f,  -3.3251f,   0},
    {BANCO_ID,    10.3302f,   3.3228f,   0},
    {BANCO_ID,     3.3287f, -10.2982f,  90},
    {BANCO_ID,    -3.3169f, -10.2982f,  90},
    {BANCO_ID,    -3.3097f,  10.3205f, -90},
    {BANCO_ID,     3.3228f,  10.3205f, -90},
    {BANCO_ID,   -10.2654f,   3.3276f, 180},
    {FAROLA_ID,   -4.2259f,  12.2841f,   0},
    {FAROLA_ID,   -4.2259f, -12.2841f,   0},
    {FAROLA_ID,  -12.2821f,  -4.2259f, -90},
    {FAROLA_ID,   12.2862f,  -4.2259f, -90},
    {FAROLA_ID,    0.0040f,  12.2841f,   0},
    {FAROLA_ID,    0.0040f, -12.2841f,   0},
    {FAROLA_ID,  -12.2821f,   0.0041f, -90},
    {FAROLA_ID,   12.2862f,   0.0041f, -90},
    {FAROLA_ID,    4.2249f,  12.2841f,   0},
    {FAROLA_ID,    4.2249f, -12.2841f,   0},
    {FAROLA_ID,  -12.2821f,   4.2249f, -90},
    {FAROLA_ID,   12.2862f,   4.2249f, -90},
    {PAPELERA_ID, -8.0319f,  12.5801f, 180},
    {PAPELERA_ID, -8.0150f, -12.5024f,   0},
};

TPrimitiva *CrearObjetoCiudad(int tipo, float x, float y, float z, float giro = 0.0f)
{
    TPrimitiva *objeto = new TPrimitiva(tipo, tipo);
    objeto->tx = x;
    objeto->ty = y;
    objeto->tz = z;
    objeto->ry = giro;
    return objeto;
}
}

//************************************************************** Clase TPrimitiva

TPrimitiva::TPrimitiva(int DL, int t)
{

    ID   = DL;
    tipo = t;
    bufferCiudad = 0;

    sx = sy = sz = 1;
    rx = ry = rz = 0;
	switch (tipo) {
		case CARRETERA_ID: {  // Creación de la carretera
		    tx = ty = tz = 0;

            memcpy(colores, coloresr_c, 8*sizeof(float));

            //************************ Cargar modelos 3ds ***********************************
            // formato 8 floats por vértice (x, y, z, A, B, C, u, v)
            modelo0 = Load3DS("../../Modelos/Road.3ds", &num_vertices0);
            modelo1 = Load3DS("../../Modelos/Lines.3ds", &num_vertices1);

            break;
		}
		case EDIFICIO_ID: {  // Creación de la carretera
		    tz = ty = 0;
            tx = -27;

            memcpy(colores, coloresr_c, 8*sizeof(float));

            //************************ Cargar modelos 3ds ***********************************
            // formato 8 floats por vértice (x, y, z, A, B, C, u, v)
            modelo0 = Load3DS("../../Modelos/Edificio.3ds", &num_vertices0);
            modelo1 = NULL;
            break;
		}
        case PAPELERA_ID:
        case PALMERA_ID:
        case PISO_ID:
        case PARQUE_ID:
        case FUENTE_ID:
        case FAROLA_ID:
        case BANCO_ID:
        case CALLES_ID: {
            tx = ty = tz = 0;
            memcpy(colores, coloresr_c, sizeof(colores));
            modelo0 = modelo1 = NULL;
            num_vertices0 = num_vertices1 = 0;

            // Cada malla se carga una vez y sus instancias comparten el buffer.
            for (size_t i = 0; i < sizeof(modelosCiudad) / sizeof(modelosCiudad[0]); ++i) {
                ModeloCiudad &modelo = modelosCiudad[i];
                if (modelo.tipo != tipo)
                    continue;

                if (modelo.vertices < 0) {
                    modelo.vertices = 0;
                    float *datos = Load3DS(modelo.ruta, &modelo.vertices);
                    if (datos && modelo.vertices > 0) {
                        for (int v = 0; v < modelo.vertices; ++v) {
                            float *vertice = datos + v * 8;
                            vertice[0] = (vertice[0] - modelo.origenX) * modelo.escala;
                            vertice[1] = (vertice[1] - modelo.origenY) * modelo.escala;
                            vertice[2] = (vertice[2] - modelo.origenZ) * modelo.escala;
                        }
                        glGenBuffers(1, &modelo.buffer);
                        glBindBuffer(GL_ARRAY_BUFFER, modelo.buffer);
                        glBufferData(GL_ARRAY_BUFFER, modelo.vertices * STRIDE, datos, GL_STATIC_DRAW);
                        glBindBuffer(GL_ARRAY_BUFFER, 0);
                    }
                    free(datos);
                }
                bufferCiudad = modelo.buffer;
                num_vertices0 = modelo.vertices;
                memcpy(colores[0], modelo.color, sizeof(modelo.color));
                break;
            }
            break;
        }
		case COCHE_ID: { // Creación del coche

		    tx = -2.0;
		    ty =  0.0;
		    tz =  0.0;
		    rr =  0.0;

		    memcpy(colores, coloresc_c, 8*sizeof(float));

            //************************ Cargar modelos 3ds ***********************************
            // formato 8 floats por vértice (x, y, z, A, B, C, u, v)
            modelo0 = Load3DS("../../Modelos/FordF250.3ds", &num_vertices0);
            modelo1 = Load3DS("../../Modelos/RuedaFord.3ds", &num_vertices1);
            break;
		}
	} // switch
}

// La carrocería, las ruedas y la cámara comparten la misma pose del coche.
glm::mat4 TPrimitiva::MatrizCoche() const
{
    // El origen del modelo está en el eje delantero. Girar entre ambos ejes.
    const glm::vec3 centro(0, 0, -distanciaEjes / 2);
    glm::mat4 modelo = glm::translate(glm::mat4(1.0f), glm::vec3(tx, ty, tz) + centro);
    modelo = glm::rotate(modelo, glm::radians(ry), glm::vec3(0, 1, 0));
    return glm::translate(modelo, -centro);
}

void __fastcall TPrimitiva::Render(int seleccion, bool reflejo)
{
    glm::mat4   modelMatrix;
    glm::mat4   modelViewMatrix;
    switch (tipo) {

        case CARRETERA_ID: {
            if (escena.show_road) {
                // Cálculo de la ModelView
                modelMatrix     = glm::mat4(1.0f);
                modelMatrix     = glm::translate(modelMatrix, glm::vec3(tx, ty, tz));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(ry), glm::vec3(0,1,0)); // rotación alrededor del eje y en radianes
                 // matriz identidad
                modelViewMatrix = escena.viewMatrix * modelMatrix;
                // Envía nuestra ModelView al Vertex Shader
                glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);

                // Pintar la carretera
                glUniform4fv(escena.uColorLocation, 1, colores[0]);
                //                   Asociamos los vértices y sus normales
                glVertexAttribPointer(escena.aPositionLocation, POSITION_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0);
                glVertexAttribPointer(escena.aNormalLocation, NORMAL_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0+3);

                glDrawArrays(GL_TRIANGLES, 0, num_vertices0);

                // Pintar las líneas
                glUniform4fv(escena.uColorLocation, 1, colores[1]);
                //                   Asociamos los vértices y sus normales
                glVertexAttribPointer(escena.aPositionLocation, POSITION_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo1);
                glVertexAttribPointer(escena.aNormalLocation, NORMAL_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo1+3);

                glDrawArrays(GL_TRIANGLES, 0, num_vertices1);


            }
            break;
        } // case CARRETERA_ID:
        case EDIFICIO_ID: {
            if (escena.show_road) {
                // Cálculo de la ModelView
                modelMatrix     = glm::mat4(1.0f); // matriz identidad

                modelMatrix     = glm::translate(modelMatrix, glm::vec3(tx, ty, tz));
                modelMatrix     = glm::rotate(modelMatrix, (float) glm::radians(ry), glm::vec3(0,1,0)); // rotación alrededor del eje y en radianes

                modelViewMatrix = escena.viewMatrix * modelMatrix;
                // Envía nuestra ModelView al Vertex Shader
                glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);

                // Pintar la carretera
                glUniform4fv(escena.uColorLocation, 1, colores[0]);
                //                   Asociamos los vértices y sus normales
                glVertexAttribPointer(escena.aPositionLocation, POSITION_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0);
                glVertexAttribPointer(escena.aNormalLocation, NORMAL_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0+3);

                glDrawArrays(GL_TRIANGLES, 0, num_vertices0);
            }
            break;
             }
        case PAPELERA_ID:
        case PALMERA_ID:
        case PISO_ID:
        case PARQUE_ID:
        case FUENTE_ID:
        case FAROLA_ID:
        case BANCO_ID:
        case CALLES_ID: {
            if (escena.show_road && bufferCiudad) {
                modelMatrix = glm::translate(glm::mat4(1.0f), glm::vec3(tx, ty, tz));
                modelMatrix = glm::rotate(modelMatrix, glm::radians(ry), glm::vec3(0, 1, 0));
                modelViewMatrix = escena.viewMatrix * modelMatrix;
                glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);
                glUniform4fv(escena.uColorLocation, 1, colores[0]);

                glBindBuffer(GL_ARRAY_BUFFER, bufferCiudad);
                glVertexAttribPointer(escena.aPositionLocation, POSITION_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, 0);
                glVertexAttribPointer(escena.aNormalLocation, NORMAL_COMPONENT_COUNT, GL_FLOAT, false, STRIDE,
                                      reinterpret_cast<const void*>(POSITION_COMPONENT_COUNT * sizeof(float)));
                glDrawArrays(GL_TRIANGLES, 0, num_vertices0);
                glBindBuffer(GL_ARRAY_BUFFER, 0);
            }
            break;
        }

        case COCHE_ID: {
            const glm::mat4 coche = MatrizCoche();
            if (escena.show_car) {
                glUniform4fv(escena.uColorLocation, 1, (const GLfloat *) colores[0]);
                // Asociamos los vértices y sus normales
                glVertexAttribPointer(escena.aPositionLocation, POSITION_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0);
                glVertexAttribPointer(escena.aNormalLocation, NORMAL_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo0+3);

                modelViewMatrix = escena.viewMatrix * coche;

                // Envía nuestra ModelView al Vertex Shader
                glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);

                glDrawArrays(GL_TRIANGLES, 0, num_vertices0);
            }


            if (escena.show_wheels)
            {
                glUniform4fv(escena.uColorLocation, 1, (const GLfloat *) colores[1]);
                // Asociamos los vértices y sus normales
                glVertexAttribPointer(escena.aPositionLocation, POSITION_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo1);
                glVertexAttribPointer(escena.aNormalLocation, NORMAL_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, modelo1+3);

                for (int eje = 0; eje < 2; ++eje) {
                    for (int lado = -1; lado <= 1; lado += 2) {
                        modelMatrix = glm::translate(coche, glm::vec3(lado * 0.95f, 0.45f, -eje * distanciaEjes));
                        modelMatrix = glm::rotate(modelMatrix, glm::radians(rr), glm::vec3(1, 0, 0));
                        if (lado > 0)
                            modelMatrix = glm::rotate(modelMatrix, glm::radians(180.0f), glm::vec3(0, 0, 1));

                        modelViewMatrix = escena.viewMatrix * modelMatrix;
                        glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, glm::value_ptr(modelViewMatrix));
                        glDrawArrays(GL_TRIANGLES, 0, num_vertices1);
                    }
                }
            }
            break;
        } // case COCHE_ID:
    } // switch

}

//************************************************************** Clase TEscena

TEscena::TEscena() {

    seleccion = 1;
    num_cars = 0;

    show_car = 1;
    show_wheels = 1;
    show_road = 1;

    // live variables usadas por GLUI en TGui
    modoDibujo = GL_FILL;
    caraFrontal = GL_CCW;
    z_buffer = 1;
    culling = 0;

    camara = LIBRE;
    vista = ANGULAR_ELEVADA;
    mostrarReferencia = 0;
    anguloOblicua = 30.0f;
    reduccionOblicua = 0.65f;
    scale = 100.0;
    view_scale_z = 1.0f;
    xy_aspect = 1;
    last_x = 0;
    last_y = 0;

    memcpy(view_position, view_position_c, 3*sizeof(float));
    memcpy(view_rotate, view_rotate_c, 16*sizeof(float));

    memcpy(light0_ambient, light0_ambient_c, 4*sizeof(float));

    memcpy(light0_ambient, light0_ambient_c, 4*sizeof(float));
    memcpy(light0_diffuse, light0_diffuse_c, 4*sizeof(float));
    memcpy(light0_specular, light0_specular_c, 4*sizeof(float));
    memcpy(light0_position, light0_position_c, 4*sizeof(float));

    memcpy(light1_ambient, light1_ambient_c, 4*sizeof(float));
    memcpy(light1_diffuse, light1_diffuse_c, 4*sizeof(float));
    memcpy(light1_specular, light1_specular_c, 4*sizeof(float));
    memcpy(light1_position, light1_position_c, 4*sizeof(float));

    memcpy(mat_ambient, mat_ambient_c, 4*sizeof(float));
    memcpy(mat_diffuse, mat_diffuse_c, 4*sizeof(float));
    memcpy(mat_specular, mat_specular_c, 4*sizeof(float));
    memcpy(mat_shininess, mat_shininess_c, 1*sizeof(float));
}

void __fastcall TEscena::InitGL()
{
    int tx, ty, tw, th;

    glCullFace(GL_BACK);
    glDepthFunc(GL_LESS);

    // Inicialización de GLEW
    std::cout << "Inicializando GLEW" << std::endl << std::endl;
    if(glewInit() != GLEW_OK)
        throw std::runtime_error("glewInit failed");

    // print out some info about the graphics drivers
    std::cout << "OpenGL version: " << glGetString(GL_VERSION) << std::endl;
    std::cout << "GLSL version: " << glGetString(GL_SHADING_LANGUAGE_VERSION) << std::endl;
    std::cout << "Vendedor: " << glGetString(GL_VENDOR) << std::endl;
    std::cout << "Renderer: " << glGetString(GL_RENDERER) << std::endl;

    // Carga de los Shaders
    std::cout << std::endl << "Cargando Shaders" << std::endl;

    Shader shader;

    std::vector<GLuint> shaders;
    shaders.push_back(shader.LoadShader("../../Shaders/VertexShader.glsl", GL_VERTEX_SHADER));
    //std::cout << "Vertex Shader: " << shader.ReturnShaderID() << std::endl;
    shaders.push_back(shader.LoadShader("../../Shaders/FragmentShader.glsl", GL_FRAGMENT_SHADER));
    //std::cout << "Fragment Shader: " << shader.ReturnShaderID() << std::endl;
    shaderProgram = new Program(shaders);

    //std::cout << "Shader Program: " << shaderProgram->ReturnProgramID() << std::endl;

    glUseProgram(shaderProgram->ReturnProgramID());
    //glValidateProgram(shaderProgram->ReturnProgramID());

    aPositionLocation=shaderProgram->attrib(A_POSITION);
    aNormalLocation=shaderProgram->attrib(A_NORMAL);

    uProjectionMatrixLocation=shaderProgram->uniform(U_PROJECTIONMATRIX);
    uMVMatrixLocation=shaderProgram->uniform(U_MVMATRIX);
    uVMatrixLocation=shaderProgram->uniform(U_VMATRIX);
    uColorLocation=shaderProgram->uniform(U_COLOR);
    uLuz0Location=shaderProgram->uniform(U_LUZ0);
    uReferenciaLocation=shaderProgram->uniform(U_REFERENCIA);

    /*
    std::cout << "a_Position Location: " << aPositionLocation << std::endl;
    std::cout << "a_Normal Location: " << aNormalLocation << std::endl;

    std::cout << "u_ProjectionMatrix Location: " << uProjectionMatrixLocation << std::endl;
    std::cout << "u_MVMatrix Location: " << uMVMatrixLocation << std::endl;
    std::cout << "u_VMatrix Location: " << uVMatrixLocation << std::endl;
    std::cout << "u_Color Location: " << uColorLocation << std::endl;
    std::cout << "u_Luz0 Location: " << uLuz0Location << std::endl;
    */

    // Habilitamos el paso de attributes
    glEnableVertexAttribArray(aPositionLocation);
    glEnableVertexAttribArray(aNormalLocation);

    // Antes de crear las subventanas, GLUI puede devolver un área vacía.
    GLUI_Master.get_viewport_area(&tx, &ty, &tw, &th);
    if (tw > 0 && th > 0)
        xy_aspect = static_cast<float>(tw) / th;
    ActualizarCamara();
}


/************************** TEscena::AddCar(TPrimitiva *car) *****************/

void __fastcall TEscena::AddCar(TPrimitiva *car)
{
    cars[num_cars] = car;
    num_cars++;
}

/******************** TEscena::AddObject(TPrimitiva *object) *****************/

void __fastcall TEscena::AddObject(TPrimitiva *object)
{
    objects.push_back(object);
}

/******************** TPrimitiva *TEscena::GetCar(int id) ********************/

TPrimitiva __fastcall *TEscena::GetCar(int id)
{
    TPrimitiva *p=NULL;

    for (int i=0; i<num_cars; i++)
    {
        if (cars[i]->ID==id)
        {
            p = cars[i];
        }

    }
    return(p);
}

/******************** TEscena::RenderCars() **********************************/

void __fastcall TEscena::RenderCars(bool reflejo) {

    for (int i=0; i<num_cars; i++)
    {
        cars[i]->Render(seleccion, reflejo);
    }
}

/******************** TEscena::RenderCars() **********************************/

void __fastcall TEscena::RenderObjects(bool reflejo) {

    for (size_t i = 0; i < objects.size(); ++i)
    {
        objects[i]->Render(seleccion, reflejo);
    }
}

// Las cámaras del vehículo usan su posición actual. Las vistas libres se
// orientan siempre con los ejes globales, independientemente de la selección.
void TEscena::ActualizarCamara()
{
    const glm::vec3 vertical(0, 1, 0);
    const glm::vec3 norte(0, 0, -1); // Up no paralelo a la mirada cenital.
    const TPrimitiva *car = GetCar(seleccion);
    if (camara != LIBRE && car) {
        const glm::mat4 coche = car->MatrizCoche();
        const glm::vec3 centro(coche * glm::vec4(0, 1, -distanciaEjes / 2, 1));
        const glm::vec3 frente(coche[2]);
        if (camara == AEREA)
            viewMatrix = glm::lookAt(centro + 22.0f * vertical, centro, norte);
        else
            viewMatrix = glm::lookAt(centro - 9.0f * frente + 4.0f * vertical, centro + frente, vertical);

        // En seguimiento, recortar antes del parachoques trasero para evitar
        // que una fachada próxima a la cámara tape el coche al girar.
        const float cercano = camara == SEGUIMIENTO ? 5.8f : 0.1f;
        projectionMatrix = glm::perspective(glm::radians(50.0f), xy_aspect, cercano, 1000.0f);
        return;
    }

    glm::vec3 desplazamiento = glm::make_vec3(view_position);
    if (vista <= ANGULAR_ELEVADA) {
        desplazamiento.z -= 190.0f * glm::max(1.0f, 1.15f / xy_aspect);
        projectionMatrix = glm::perspective(glm::radians(45.0f), xy_aspect, 0.1f, 1000.0f);
    } else {
        // Ajustar el encuadre a las tres manzanas por lado y al área útil de GLUI.
        float semialto = glm::max(58.0f, 78.0f / xy_aspect);
        glm::mat4 cizalla(1.0f);
        if (vista >= CABALLERA) {
            const float angulo = glm::radians(vista == OBLICUA_GENERAL ? anguloOblicua : 45.0f);
            const float k = vista == OBLICUA_GENERAL ? reduccionOblicua : (vista == CABINET ? 0.5f : 1.0f);
            // En GLM el primer índice es la columna. La profundidad -Z
            // se proyecta en el plano XY sin alterar la coordenada de profundidad.
            cizalla[2][0] = -k * std::cos(angulo);
            cizalla[2][1] = -k * std::sin(angulo);
            // Mantener la misma escala XY al comparar reducciones y ángulos.
            semialto = glm::max(62.0f, 106.0f / xy_aspect);
        }
        const float semiancho = semialto * xy_aspect;
        projectionMatrix = glm::ortho(-semiancho, semiancho, -semialto, semialto, -1000.0f, 1000.0f) * cizalla;
    }

    // Los controles manuales se aplican sobre la orientación de referencia.
    const glm::vec3 up = vista == PLANTA ? norte : vertical;
    viewMatrix = glm::translate(glm::mat4(1.0f), desplazamiento);
    viewMatrix = glm::scale(viewMatrix, glm::vec3(1, 1, view_scale_z));
    viewMatrix *= glm::make_mat4(view_rotate);
    viewMatrix *= glm::lookAt(glm::vec3(0), -vistas[vista].desde, up);
    viewMatrix = glm::scale(viewMatrix, glm::vec3(scale / 100.0f));
    viewMatrix = glm::translate(viewMatrix, glm::vec3(0, -5, 0));
}

void TEscena::RenderReferencia()
{
    // Cuatro aristas por eje global, agrupadas en X (rojo), Y (verde) y Z (azul).
    static const GLfloat vertices[][3] = {
        {-16,0,-16}, {16,0,-16}, {-16,32,-16}, {16,32,-16},
        {-16,0, 16}, {16,0, 16}, {-16,32, 16}, {16,32, 16},
        {-16,0,-16}, {-16,32,-16}, {16,0,-16}, {16,32,-16},
        {-16,0, 16}, {-16,32, 16}, {16,0, 16}, {16,32, 16},
        {-16,0,-16}, {-16,0,16}, {16,0,-16}, {16,0,16},
        {-16,32,-16}, {-16,32,16}, {16,32,-16}, {16,32,16}
    };
    static const GLfloat colores[][4] = {
        {1, 0.12f, 0.1f, 1}, {0.1f, 1, 0.1f, 1}, {0.1f, 0.15f, 1, 1}
    };

    // Superponer incluso las aristas ocultas para comprobar los puntos de fuga.
    const GLboolean profundidad = glIsEnabled(GL_DEPTH_TEST);
    glDisable(GL_DEPTH_TEST);
    glUniform1i(uReferenciaLocation, 1);
    glUniformMatrix4fv(uMVMatrixLocation, 1, GL_FALSE, glm::value_ptr(viewMatrix));
    glVertexAttribPointer(aPositionLocation, 3, GL_FLOAT, GL_FALSE, 0, vertices);
    glDisableVertexAttribArray(aNormalLocation);
    glLineWidth(2.0f);
    for (int eje = 0; eje < 3; ++eje) {
        glUniform4fv(uColorLocation, 1, colores[eje]);
        glDrawArrays(GL_LINES, 8 * eje, 8);
    }
    glLineWidth(1.0f);
    glEnableVertexAttribArray(aNormalLocation);
    glUniform1i(uReferenciaLocation, 0);
    if (profundidad)
        glEnable(GL_DEPTH_TEST);
}

/***************************************** TEscena::Render() *****************/

void __fastcall TEscena::Render()
{
    glClearColor(0.0, 0.7, 0.9, 1.0);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (culling) glEnable(GL_CULL_FACE);
    else glDisable(GL_CULL_FACE);
    if (z_buffer) glEnable(GL_DEPTH_TEST);
    else glDisable(GL_DEPTH_TEST);
    glFrontFace(caraFrontal);
    glPolygonMode(GL_FRONT_AND_BACK, modoDibujo);

    ActualizarCamara();
    glUniformMatrix4fv(uProjectionMatrixLocation, 1, GL_FALSE, glm::value_ptr(projectionMatrix));
    glUniform1i(uLuz0Location, gui.light0_enabled);
    glUniformMatrix4fv(uVMatrixLocation, 1, GL_FALSE, glm::value_ptr(viewMatrix));

    // Dibujar carretera y objetos
    RenderObjects(seleccion);

    // Dibujar coches
    RenderCars(seleccion);
    if (mostrarReferencia)
        RenderReferencia();

    glutSwapBuffers();
}

// Selecciona un objeto a través del ratón
void __fastcall TEscena::Pick3D(int mouse_x, int mouse_y)
{
}

// Crea todo el escenario
void __fastcall TEscena::CrearEscenario()
{
    // La malla de carretera cubre un cuadrante de la ciudad.
    for (int z = -1; z <= 1; z += 2) {
        for (int x = -1; x <= 1; x += 2) {
            AddObject(CrearObjetoCiudad(CALLES_ID, x * pasoManzana, 0, z * pasoManzana));
        }
    }

    for (int fila = -1; fila <= 1; ++fila) {
        for (int columna = -1; columna <= 1; ++columna) {
            const float x = columna * pasoManzana;
            const float z = fila * pasoManzana;
            const int tipo = fila == 0 && columna == 0 ? PARQUE_ID : PISO_ID;
            AddObject(CrearObjetoCiudad(tipo, x, 0, z));
            for (size_t i = 0; i < sizeof(mobiliario) / sizeof(mobiliario[0]); ++i) {
                const PosicionMobiliario &objeto = mobiliario[i];
                const float y = objeto.tipo == FAROLA_ID ? superficieCiudad : 0.0f;
                AddObject(CrearObjetoCiudad(objeto.tipo, x + objeto.x, y, z + objeto.z, objeto.giro));
            }
        }
    }
    AddObject(CrearObjetoCiudad(FUENTE_ID, 0, 0, 0));

    TPrimitiva *car1 = new TPrimitiva(1, COCHE_ID);
    car1->tx = -19.5f;
    car1->ty = superficieCiudad;

    TPrimitiva *car2 = new TPrimitiva(2, COCHE_ID);
    car2->colores[0][0] = 0.1;
    car2->colores[0][1] = 0.4;
    car2->colores[0][2] = 0.9;
    car2->colores[0][3] = 1.0;
    car2->tx = -15.5f;
    car2->ty = superficieCiudad;
    car2->tz = 3;
    AddCar(car1);
    AddCar(car2);
}

//************************************************************** Clase TGui

TGui::TGui() : botonVista(-1), modificadoresVista(0), movioVista(false)
{
    sel = 1;
    enable_panel2 = 1;
    light0_enabled = 1;
    light1_enabled = 1;
    light0_intensity = 0.8;
    light1_intensity = 0.8;
    memcpy(light0_position, light0_position_c, 4*sizeof(float));
    memcpy(light1_position, light1_position_c, 4*sizeof(float));
}

void controlCallback(int control)
{
    gui.ControlCallback(control);
}

void __fastcall TGui::Init(int main_window) {

    /****************************************************/
    /*        Código con el interfaz Gráfico GLUI       */
    /****************************************************/
    printf( "GLUI version: %3.2f\n", GLUI_Master.get_version() );

    window_id = main_window;

    /*** Crea a ventana lateral ***/
    glui = GLUI_Master.create_glui_subwindow( window_id, GLUI_SUBWINDOW_RIGHT );

    // Añade una separación
    new GLUI_StaticText( glui, "" );

    // Añade un panel con texto con el valor de la selección
    GLUI_Panel *panel0 = new GLUI_Panel(glui, "Seleccion");
    GLUI_RadioGroup *radioGroup = new GLUI_RadioGroup(panel0, &sel, SEL_ID, controlCallback);
    glui->add_radiobutton_to_group(radioGroup, "NINGUNO");


    glui->add_radiobutton_to_group(radioGroup, "COCHE 1");
    glui->add_radiobutton_to_group(radioGroup, "COCHE 2");

    GLUI_Panel *panelVista = new GLUI_Panel(glui, "Camara y proyeccion");
    GLUI_Listbox *camara = new GLUI_Listbox(panelVista, "Camara", &escena.camara, CAMARA_ID, controlCallback);
    camara->add_item(LIBRE, "Libre");
    camara->add_item(AEREA, "Aerea");
    camara->add_item(SEGUIMIENTO, "Seguimiento");

    const int inicial = escena.vista;
    GLUI_Listbox *vista = new GLUI_Listbox(panelVista, "Vista libre", &escena.vista, VISTA_ID, controlCallback);
    for (int i = 0; i <= OBLICUA_GENERAL; ++i)
        vista->add_item(i, vistas[i].nombre);
    vista->set_int_val(inicial);

    angulo = new GLUI_Spinner(panelVista, "Angulo (grados)", &escena.anguloOblicua);
    angulo->set_float_limits(0.0f, 360.0f);
    reduccion = new GLUI_Spinner(panelVista, "Reduccion", &escena.reduccionOblicua);
    reduccion->set_float_limits(0.0f, 1.0f);
    new GLUI_Checkbox(panelVista, "Cubo de referencia XYZ", &escena.mostrarReferencia);
    ActualizarControlesVista();

    obj_panel = new GLUI_Rollout(glui, "Propiedades", true );

    /***** Control para las propiedades de escena *****/

    GLUI_Listbox *modo = new GLUI_Listbox(obj_panel, "Modo", &escena.modoDibujo);
    modo->add_item(GL_FILL, "Solido");
    modo->add_item(GL_LINE, "Alambrico");
    modo->add_item(GL_POINT, "Puntos");
    GLUI_Listbox *frontal = new GLUI_Listbox(obj_panel, "Frontal", &escena.caraFrontal);
    frontal->add_item(GL_CCW, "Antihorario (CCW)");
    frontal->add_item(GL_CW, "Horario (CW)");
    glui->add_column_to_panel(obj_panel, true);
    new GLUI_Checkbox(obj_panel, "Culling", &escena.culling);
    new GLUI_Checkbox(obj_panel, "Z Buffer", &escena.z_buffer);

    /******** Añade controles para las luces ********/

    // Añade una separación
    new GLUI_StaticText( glui, "" );

    GLUI_Rollout *roll_lights = new GLUI_Rollout(glui, "Luces", false );

    GLUI_Panel *light0 = new GLUI_Panel( roll_lights, "Luz 1" );
    GLUI_Panel *light1 = new GLUI_Panel( roll_lights, "Luz 2" );

    new GLUI_Checkbox( light0, "Encendida", &light0_enabled, LIGHT0_ENABLED_ID, controlCallback );
    light0_spinner = new GLUI_Spinner( light0, "Intensidad:", &light0_intensity,
                            LIGHT0_INTENSITY_ID, controlCallback );
    light0_spinner->set_float_limits( 0.0, 1.0 );
    GLUI_Scrollbar *sb;
    sb = new GLUI_Scrollbar( light0, "X",GLUI_SCROLL_HORIZONTAL,
                            &escena.light0_position[0],LIGHT0_POSITION_ID,controlCallback);
    sb->set_float_limits(-100,100);
    sb = new GLUI_Scrollbar( light0, "Y",GLUI_SCROLL_HORIZONTAL,
                            &escena.light0_position[1],LIGHT0_POSITION_ID,controlCallback);
    sb->set_float_limits(-100,100);
    sb = new GLUI_Scrollbar( light0, "Z",GLUI_SCROLL_HORIZONTAL,
                            &escena.light0_position[2],LIGHT0_POSITION_ID,controlCallback);
    sb->set_float_limits(-100,100);

    new GLUI_Checkbox( light1, "Encendida", &light1_enabled, LIGHT1_ENABLED_ID, controlCallback );
    light1_spinner = new GLUI_Spinner( light1, "Intensidad:", &light1_intensity,
                            LIGHT1_INTENSITY_ID, controlCallback );
    light1_spinner->set_float_limits( 0.0, 1.0 );
    sb = new GLUI_Scrollbar( light1, "X",GLUI_SCROLL_HORIZONTAL,
                            &escena.light1_position[0],LIGHT1_POSITION_ID,controlCallback);
    sb->set_float_limits(-100,100);
    sb = new GLUI_Scrollbar( light1, "Y",GLUI_SCROLL_HORIZONTAL,
                            &escena.light1_position[1],LIGHT1_POSITION_ID,controlCallback);
    sb->set_float_limits(-100,100);
    sb = new GLUI_Scrollbar( light1, "Z",GLUI_SCROLL_HORIZONTAL,
                            &escena.light1_position[2],LIGHT1_POSITION_ID,controlCallback);
    sb->set_float_limits(-100,100);


    // Añade una separación
    new GLUI_StaticText( glui, "" );

    /***  Rollout de Opciones ***/
    GLUI_Rollout *options = new GLUI_Rollout(glui, "Opciones", false );
    new GLUI_Checkbox( options, "Dibujar Coche", &escena.show_car );
    new GLUI_Checkbox( options, "Dibujar Ruedas", &escena.show_wheels );
    new GLUI_Checkbox( options, "Dibujar Carretera", &escena.show_road );


    /*** Disable/Enable botones ***/
    // Añade una separación
    new GLUI_StaticText( glui, "" );
    new GLUI_Checkbox( glui, "Permitir Movimiento", &enable_panel2 );
    // Añade una separación
    new GLUI_StaticText( glui, "" );
    new GLUI_Button( glui, "Resetear Posicion", RESET_ID, controlCallback );

    // Añade una separación
    new GLUI_StaticText( glui, "" );

    new GLUI_Separator( glui );

     // Añade una separación
    new GLUI_StaticText( glui, "" );

    new GLUI_StaticText( glui, "  Autor:" );
    new GLUI_StaticText( glui, "  2012-2022 (C) Juan Antonio Puchol  " );

    // Añade una separación
    new GLUI_StaticText( glui, "" );

    new GLUI_Separator( glui );

    // Añade una separación
    new GLUI_StaticText( glui, "" );

    /****** A 'quit' button *****/
    new GLUI_Button( glui, "Salir", 0,(GLUI_Update_CB)exit );

    // Crea la subventana inferior
    glui2 = GLUI_Master.create_glui_subwindow( window_id, GLUI_SUBWINDOW_BOTTOM );

    /**** Link windows to GLUI, and register idle callback ******/
    glui->set_main_gfx_window( window_id );
    glui2->set_main_gfx_window( window_id );

    view_rot = new GLUI_Rotation(glui2, "Rotacion Escena", escena.view_rotate );
    view_rot->set_spin( 1.0 );
    new GLUI_Column( glui2, false );
    GLUI_Translation *trans_xy = new GLUI_Translation(glui2, "Traslacion Escena XY", GLUI_TRANSLATION_XY, escena.view_position );
    trans_xy->set_speed( .005 );
    new GLUI_Column( glui2, false );
    GLUI_Translation *trans_x =  new GLUI_Translation(glui2, "Traslacion Escena X", GLUI_TRANSLATION_X, escena.view_position );
    trans_x->set_speed( .005 );
    new GLUI_Column( glui2, false );
    GLUI_Translation *trans_y = new GLUI_Translation( glui2, "Traslacion Escena Y", GLUI_TRANSLATION_Y, &escena.view_position[1] );
    trans_y->set_speed( .005 );
    new GLUI_Column( glui2, false );
    GLUI_Translation *trans_z = new GLUI_Translation( glui2, "Traslacion Escena Z", GLUI_TRANSLATION_Z, &escena.scale );
    trans_z->set_speed( .005 );

}

void TGui::ActualizarControlesVista()
{
    if (escena.camara == LIBRE && escena.vista == OBLICUA_GENERAL) {
        angulo->enable();
        reduccion->enable();
    } else {
        angulo->disable();
        reduccion->disable();
    }
}

/**************************************** TGui::ControlCallback() *******************/

void __fastcall TGui::ControlCallback( int control )
{
    switch (control) {
        case LIGHT0_ENABLED_ID: {
            if ( light0_enabled )
                light0_spinner->enable();
            else
                light0_spinner->disable();
            break;
        }
        case LIGHT1_ENABLED_ID: {
            if ( light1_enabled )
                light1_spinner->enable();
            else
                light1_spinner->disable();
            break;
        }
        case LIGHT0_INTENSITY_ID: {

            float v[] = {
                escena.light0_diffuse[0],  escena.light0_diffuse[1],
                escena.light0_diffuse[2],  escena.light0_diffuse[3] };

            v[0] *= light0_intensity;
            v[1] *= light0_intensity;
            v[2] *= light0_intensity;
            break;
        }
        case LIGHT1_INTENSITY_ID: {

            float v[] = {
                escena.light1_diffuse[0],  escena.light1_diffuse[1],
                escena.light1_diffuse[2],  escena.light1_diffuse[3] };

            v[0] *= light1_intensity;
            v[1] *= light1_intensity;
            v[2] *= light1_intensity;
            break;
        }
        case ENABLE_ID: {
            glui2->enable();
            break;
        }
        case DISABLE_ID: {
            glui2->disable();
            break;
        }
        case VISTA_ID:
        case RESET_ID: {
            // Recuperar la orientación global de la vista, sin arrastrar giros previos.
            escena.camara = LIBRE;
            memcpy(escena.view_position, view_position_c, sizeof(escena.view_position));
            view_rot->reset();
            memcpy(escena.view_rotate, view_rotate_c, sizeof(escena.view_rotate));
            escena.scale = 100.0f;
            escena.view_scale_z = 1.0f;
            botonVista = -1;
            glui2->sync_live();
            glui->sync_live();
            ActualizarControlesVista();
            break;
        }
        case CAMARA_ID: {
            if (escena.camara != LIBRE && !escena.GetCar(escena.seleccion)) {
                if (escena.num_cars > 0)
                    sel = escena.seleccion = escena.cars[0]->ID;
                else
                    escena.camara = LIBRE;
            }
            botonVista = -1;
            glui->sync_live();
            ActualizarControlesVista();
            break;
        }
        case SEL_ID: {
            escena.seleccion = sel;
            if (!sel) {
                escena.camara = LIBRE;
                glui->sync_live();
                ActualizarControlesVista();
            }
            break;
        }
  } // switch
}

/***************************************** TGui::Idle() ***********/

void __fastcall TGui::Idle( void )
{
  /* According to the GLUT specification, the current window is
     undefined during an idle callback.  So we need to explicitly change
     it if necessary */
  if ( glutGetWindow() != window_id )
    glutSetWindow(window_id);

  /*  GLUI_Master.sync_live_all();  -- not needed - nothing to sync in this
                                       application  */
    if (enable_panel2 && escena.camara == LIBRE)
        glui2->enable();
    else
        glui2->disable();

  glutPostRedisplay();
}

/**************************************** TGui::reshape() *************/

void __fastcall TGui::Reshape( int xx, int yy )
{
    int x, y, ancho, alto;
    GLUI_Master.get_viewport_area( &x, &y, &ancho, &alto );
    // Al minimizar, conservar la última proporción válida hasta restaurar.
    if (ancho <= 0 || alto <= 0)
        return;

    glViewport(x, y, ancho, alto);
    escena.xy_aspect = static_cast<float>(ancho) / alto;
    glutPostRedisplay();
}

/***************************************** gui::motion() **********/

void __fastcall TGui::Motion(int x, int y)
{
    if (botonVista < 0)
        return;

    const int dx = x - escena.last_x;
    const int dy = y - escena.last_y;
    escena.last_x = x;
    escena.last_y = y;
    if (dx == 0 && dy == 0)
        return;

    const bool primerMovimiento = !movioVista;
    movioVista = true;
    if (!enable_panel2 || escena.camara != LIBRE)
        return;

    if (primerMovimiento) {
        // Detener la inercia de GLUI conservando la orientación actual.
        const glm::mat4 giro = glm::make_mat4(escena.view_rotate);
        view_rot->reset();
        memcpy(escena.view_rotate, glm::value_ptr(giro), sizeof(escena.view_rotate));
    }

    const bool ejeZ = (modificadoresVista & GLUT_ACTIVE_CTRL) != 0;
    if (botonVista == GLUT_RIGHT_BUTTON) {
        const float factor = std::exp(-0.01f * dy);
        if (ejeZ)
            escena.view_scale_z = glm::clamp(escena.view_scale_z * factor, 0.2f, 5.0f);
        else
            escena.scale = glm::clamp(escena.scale * factor, 5.0f, 800.0f);
    } else if (modificadoresVista & GLUT_ACTIVE_SHIFT) {
        GLint viewport[4];
        glGetIntegerv(GL_VIEWPORT, viewport);
        if (viewport[3] > 0) {
            // En ortográfica la escala de pantalla no depende de la distancia.
            const float distancia = escena.vista <= ANGULAR_ELEVADA
                ? glm::max(1.0f, std::fabs(escena.viewMatrix[3][2])) : 1.0f;
            const float unidades = 2.0f * distancia / (viewport[3] * escena.projectionMatrix[1][1]);
            if (ejeZ) {
                escena.view_position[2] -= dy * unidades;
            } else {
                escena.view_position[0] += dx * unidades;
                escena.view_position[1] -= dy * unidades;
            }
        }
    } else {
        const float paso = glm::radians(0.35f);
        glm::mat4 giro(1.0f);
        if (ejeZ) {
            giro = glm::rotate(giro, dx * paso, glm::vec3(0, 0, 1));
        } else {
            giro = glm::rotate(giro, dy * paso, glm::vec3(1, 0, 0));
            giro = glm::rotate(giro, dx * paso, glm::vec3(0, 1, 0));
        }
        giro *= glm::make_mat4(escena.view_rotate);
        memcpy(escena.view_rotate, glm::value_ptr(giro), sizeof(escena.view_rotate));
    }

    glui2->sync_live();
    glutPostRedisplay();
}

/***************************************** gui::Mouse() **********/

void __fastcall TGui::Mouse(int button, int button_state, int x, int y)
{
    if (button_state == GLUT_DOWN && botonVista < 0 &&
        (button == GLUT_LEFT_BUTTON || button == GLUT_RIGHT_BUTTON)) {
        botonVista = button;
        // GLUT entrega los modificadores al pulsar el botón.
        modificadoresVista = glutGetModifiers();
        movioVista = false;
        escena.last_x = x;
        escena.last_y = y;
    } else if (button_state == GLUT_UP && button == botonVista) {
        botonVista = -1;
        if (button == GLUT_LEFT_BUTTON && modificadoresVista == 0 && !movioVista &&
            x == escena.last_x && y == escena.last_y)
            escena.Pick3D(x, y);
    }
}
