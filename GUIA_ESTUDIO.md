# CarGL · Guía de estudio para el examen

**Práctica 2 de Gráficos por Computador** · 20 de diciembre de 2026 · [Abrir el PDF](GUIA_ESTUDIO.pdf) · [Versión del código estudiada](https://github.com/oscuro088/GC/tree/68e2f5f30384d13980e6936dae39c74836c5a050)

Empieza con el ejemplo de iluminación ambiental del [1.12](#tema-12). Tapa el código e intenta reconstruirlo. Después explica qué cambia en pantalla y abre la respuesta de examen para comprobar tu razonamiento. Los fragmentos son extractos literales. Los números de línea son los del archivo enlazado y cada bloque conserva el contexto de su función en el enlace.

**Estado de la práctica.** Hay 15 de 16 apartados obligatorios completos. En 1.2 queda el modelo propio. El 1.17 es opcional. Para localizar algo rápido, consulta [la guía de líneas](GUIA_CODIGO.txt). Para preparar la demostración, utiliza [la checklist](CHECKLIST.md).

<a id="indice"></a>

## Índice

- [Inicio · Del panel al píxel](#tema-0)
- [1.1 · Cargar y colocar modelos 3DS](#tema-1)
- [1.2 · Conducir y animar las ruedas](#tema-2)
- [1.3 · Cámara libre, aérea y de seguimiento](#tema-3)
- [1.4 · Seleccionar un coche con stencil](#tema-4)
- [1.5 · Doce vistas y tres familias de proyección](#tema-5)
- [1.6 · Controlar la cámara con el ratón](#tema-6)
- [1.7 · Descartar caras posteriores](#tema-7)
- [1.8 · Elegir la cara frontal](#tema-8)
- [1.9 · Dibujar sólido, alámbrico o puntos](#tema-9)
- [1.10 · Resolver qué superficie queda delante](#tema-10)
- [1.11 · Calcular el brillo especular](#tema-11)
- [1.12 · Regular la iluminación ambiental](#tema-12)
- [1.13 · Controlar tres luces puntuales](#tema-13)
- [1.14 · Dar a cada superficie un material](#tema-14)
- [1.15 · Texturas de color y coordenadas UV](#tema-15)
- [1.16 · Sombreado plano, Gouraud y Phong](#tema-16)
- [1.17 · Ampliación propuesta · estilo de cómic](#tema-17)

<a id="tema-0"></a>

## Inicio · Del panel al píxel

Empieza por una casilla. Localiza la variable que cambia, quién la lee y qué llamada de OpenGL produce el efecto. Esa secuencia sirve para reconstruir casi toda la práctica.

### El arranque de CarGL

[main.cpp · líneas 174–181](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/main.cpp#L174-L181)

```cpp
// Inicializa los valores de OpenGL para esta Aplicación
escena.InitGL();
escena.CrearEscenario();
gui.Init(main_window);

glutDisplayFunc( Render );
GLUI_Master.set_glutReshapeFunc( Reshape );
GLUI_Master.set_glutKeyboardFunc( Keyboard );
```

- 175–177. `InitGL()` prepara OpenGL y los shaders. `CrearEscenario()` crea los objetos antes de construir el panel, que necesita las direcciones de memoria de los colores de ambos coches.
- 179–181. GLUT conserva las funciones que debe llamar al redibujar, redimensionar o recibir una tecla. `glutMainLoop()`, en la línea 192, espera eventos. El programa sigue vivo dentro de ese bucle.

### Enlazar las dos etapas

[Objects.cpp · líneas 523–531](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L523-L531)

```cpp
std::vector<GLuint> shaders;
// Las dos etapas comparten el mismo cálculo de iluminación.
shaders.push_back(shader.LoadShader("../../Shaders/Iluminacion.glsl", GL_VERTEX_SHADER));
shaders.push_back(shader.LoadShader("../../Shaders/Iluminacion.glsl", GL_FRAGMENT_SHADER));
shaders.push_back(shader.LoadShader("../../Shaders/VertexShader.glsl", GL_VERTEX_SHADER));
//std::cout << "Vertex Shader: " << shader.ReturnShaderID() << std::endl;
shaders.push_back(shader.LoadShader("../../Shaders/FragmentShader.glsl", GL_FRAGMENT_SHADER));
//std::cout << "Fragment Shader: " << shader.ReturnShaderID() << std::endl;
shaderProgram = new Program(shaders);
```

- 525–526. La función `iluminar` se compila para dos etapas. Una permite calcular luz por vértice y la otra por fragmento. 527–531. Cada etapa aporta además su propio `main`. `Program.cpp`, líneas 14–39, adjunta los módulos, enlaza y comprueba el resultado.
- `Shader.cpp`, líneas 7–44, lee y compila cada archivo. Las rutas parten de `bin/Release` o `bin/Debug`. Si falta un módulo, busca el primer mensaje de compilación o enlace en la consola de Debug.

### Datos que cambian en cada fotograma

[Objects.cpp · líneas 766–770](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L766-L770)

```cpp
ActualizarCamara();
glUniformMatrix4fv(uProjectionMatrixLocation, 1, GL_FALSE, glm::value_ptr(projectionMatrix));
glUniformMatrix4fv(uInvVistaLocation, 1, GL_FALSE, glm::value_ptr(glm::inverse(viewMatrix)));
glUniform1i(uSombreadoLocation, sombreado);
glUniform1f(uAmbienteLocation, ambiente);
```

- 766. La cámara calcula dos matrices. 767. Se envía la proyección. 768. La inversa de la vista permite reconstruir posiciones del mundo para iluminar. 769–770. Se envían un entero y un decimal.
- Un atributo varía por vértice. Un `uniform` mantiene su valor durante un dibujo. Un dato `out` del shader de vértices llega al de fragmentos como `in` y normalmente se interpola.

### Leer el orden de las matrices

[Shaders/VertexShader.glsl · líneas 22–24](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Shaders/VertexShader.glsl#L22-L24)

```glsl
v_Vista = u_MVMatrix * a_Position;
v_Normal = mat3(u_MVMatrix) * a_Normal;
gl_Position = u_ProjectionMatrix * v_Vista;
```

- La operación completa es `P · V · M · posición`. Se lee desde la derecha. Model coloca el objeto en el mundo. View expresa el mundo desde el observador. Projection da coordenadas de recorte. Después OpenGL divide por W y transforma al viewport.
- Un vértice es un punto de la malla. Al rasterizar un triángulo se generan fragmentos que pueden contribuir a los píxeles. Las pruebas de profundidad y stencil pueden rechazarlos.

### Cómo orientarte en los archivos

`Objects.h` declara datos y métodos. `Objects.cpp` contiene `TPrimitiva` para cada objeto, `TEscena` para el conjunto y `TGui` para la interfaz. `main.cpp` registra los eventos. Cada enlace de código abre las líneas de la versión estudiada. En Code::Blocks, Ctrl+G salta a una línea y Ctrl+F busca una función.

> **Prueba práctica**<br>
> Busca `ambiente` y sigue el recorrido del apartado 1.12. Después repítelo con `z_buffer`.

**Pregunta de examen**<br>
¿Todas las casillas necesitan un uniform?

<details>
<summary>Ver respuesta razonada</summary>

Solo si el shader necesita ese dato. El ambiente llega al shader. La profundidad se controla desde C++ activando o desactivando una prueba de OpenGL.

</details>

[Volver al índice](#indice)

<a id="tema-1"></a>

## 1.1 · Cargar y colocar modelos 3DS

Una palmera se carga una vez y se dibuja en muchos lugares. La malla contiene la forma. Cada instancia conserva su posición y su giro.

### Del fichero al búfer de vértices

[Objects.cpp · líneas 198–211](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L198-L211)

```cpp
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
```

- 198–201. El contador negativo distingue una malla aún sin cargar. `Load3DS` devuelve un bloque de datos y escribe el número de vértices a través del puntero. En `load3ds.c`, 382–408, abre el 3DS, procesa sus bloques y llama a `create_mesh`.
- 202–207. Cada vértice ocupa ocho valores. Se resta el origen exportado a las tres coordenadas y se aplica la escala. Así el objeto gira alrededor de su referencia local. El array `modelosCiudad`, líneas 82–91, proporciona ruta, color, origen y escala.
- 208–211. Se reserva un VBO, se enlaza y se copian `vertices × STRIDE` bytes. `GL_STATIC_DRAW` expresa que estos datos se reutilizan. Las líneas 213–217 liberan la copia temporal y guardan el identificador compartido.

### Repetir una manzana

[Objects.cpp · líneas 819–829](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L819-L829)

```cpp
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
```

- 819–824. Tres filas por tres columnas producen nueve posiciones. El producto por `pasoManzana` separa sus centros. Solo la pareja (0, 0) elige parque.
- 825–828. Se suma la posición de cada elemento al centro de la manzana. `CrearObjetoCiudad`, 132–140, guarda traslación y giro. La Y de las farolas se ajusta al pavimento. La fuente se añade una sola vez en la línea 832, fuera del bucle.

### Dibujar una copia

[Objects.cpp · líneas 349–358](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L349-L358)

```cpp
modelMatrix = glm::translate(glm::mat4(1.0f), glm::vec3(tx, ty, tz));
modelMatrix = glm::rotate(modelMatrix, glm::radians(ry), glm::vec3(0, 1, 0));
modelViewMatrix = escena.viewMatrix * modelMatrix;
glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, &modelViewMatrix[0][0]);
glUniform4fv(escena.uColorLocation, 1, colores[0]);

glBindBuffer(GL_ARRAY_BUFFER, bufferCiudad);
glVertexAttribPointer(escena.aPositionLocation, POSITION_COMPONENT_COUNT, GL_FLOAT, false, STRIDE, 0);
glVertexAttribPointer(escena.aNormalLocation, NORMAL_COMPONENT_COUNT, GL_FLOAT, false, STRIDE,
                      reinterpret_cast<const void*>(POSITION_COMPONENT_COUNT * sizeof(float)));
```

- 349–353. GLM construye `T · R`. Primero rota el vértice local y después lo traslada. Al multiplicar por la vista se obtiene ModelView. Se envían esa matriz y el color.
- 355–358. Posición y normal leen el mismo VBO. La posición empieza en el byte 0 y la normal tras tres floats, en el byte 12. Ambos saltan 32 bytes para llegar al siguiente vértice.
- El apartado 1.15 conecta las UV antes del dibujo. En la línea 374, `glDrawArrays` forma un triángulo por cada grupo de tres vértices. La línea 380 desvincula el VBO porque el coche usa punteros a memoria de la CPU.

> **Prueba práctica**<br>
> Selecciona planta. Cuenta cuatro trozos de carretera, nueve bases, 30 elementos por manzana y una fuente. En total son 284 objetos, además de los dos coches.

**Pregunta de examen**<br>
¿Cómo colocarías dos bancos idénticos mirando en sentidos opuestos?

<details>
<summary>Ver respuesta razonada</summary>

Reutilizaría la misma malla. Crearía dos instancias con sus posiciones y giros separados 180 grados. Cambiaría la matriz Model en cada dibujo.

</details>

[Volver al índice](#indice)

<a id="tema-2"></a>

## 1.2 · Conducir y animar las ruedas

El Ford avanza por arcos. Las ruedas interiores y exteriores recorren distancias distintas. El vehículo propio que exige el PDF sigue pendiente.

### Combinar dos teclas

[main.cpp · líneas 141–152](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/main.cpp#L141-L152)

```cpp
void Idle()
{
    const unsigned int ahora = glutGet(GLUT_ELAPSED_TIME);
    static unsigned int anterior = ahora;
    const float dt = glm::min((ahora - anterior) * 0.001f, 0.1f);
    anterior = ahora;

    TPrimitiva *coche = escena.GetCar(escena.seleccion);
    if (coche && dt > 0)
        coche->Conducir(dt, arriba - abajo, izquierda - derecha);
    gui.Idle();
}
```

- `Flecha`, 103–117, guarda cuatro estados. Las funciones registradas en 182–184 reciben pulsaciones y liberaciones. Al sacar el puntero se limpian para impedir que una tecla quede activa.
- 143–146. Se resta el instante anterior en milisegundos y se pasa a segundos. El límite de 0,1 evita saltos después de una pausa. A menos de 10 actualizaciones por segundo se avanzará más despacio.
- 148–151. La diferencia de dos booleanos produce −1, 0 o 1. Se calcula por separado para marcha y dirección. Dos teclas opuestas se anulan. Sin coche seleccionado no se conduce.

### Calcular el arco del eje trasero

[Objects.cpp · líneas 242–253](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L242-L253)

```cpp
const float paso = 100.0f * dt;
volante += glm::clamp(30.0f * giro - volante, -paso, paso);
const float curvatura = std::tan(glm::radians(volante)) / distanciaEjes;
const float avance = 6.0f * marcha * dt;

// El centro del eje trasero recorre un arco. En marcha atrás se invierte el giro.
const float medioGiro = avance * curvatura / 2;
const float cuerda = medioGiro == 0 ? avance : avance * std::sin(medioGiro) / medioGiro;
const float rumbo = glm::radians(ry) + medioGiro;
tx += cuerda * std::sin(rumbo);
tz += cuerda * std::cos(rumbo);
ry = std::fmod(ry + glm::degrees(2 * medioGiro), 360.0f);
```

- 242–245. La dirección se acerca a −30°, 0° o 30° a razón de 100° por segundo. La curvatura es `tan(ángulo) / distanciaEjes`. La distancia con signo es velocidad por tiempo.
- 248–250. El cambio de orientación en radianes es distancia por curvatura. Se usa la mitad para obtener el rumbo a mitad del giro. La cuerda une los extremos del arco. Para giro cero se usa el avance directamente y se evita dividir por cero.
- 251–253. El Ford mira a +Z, por eso X usa seno y Z coseno. `ry` acumula el giro en grados. Si la marcha es cero, la posición y la orientación de la carrocería permanecen fijas. Al retroceder se invierte el signo.

### Dirección de Ackermann y rodamiento

[Objects.cpp · líneas 256–262](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L256-L262)

```cpp
for (int i = 0; i < 4; ++i) {
    const float frontal = 1 - ruedas[i].x * curvatura;
    const float lateral = (ruedas[i].z + distanciaEjes) * curvatura;
    direccion[i] = std::atan2(lateral, frontal);
    const float recorrido = avance * std::sqrt(frontal * frontal + lateral * lateral);
    rodadura[i] = std::fmod(rodadura[i] + recorrido / radioRueda, glm::radians(360.0f));
}
```

- 257–258. Se evalúa el movimiento local en el centro de cada rueda. La coordenada X distingue los lados. La distancia al eje trasero es `z + distanciaEjes`, cero detrás y 4,24 delante.
- 259. `atan2(lateral, frontal)` da la dirección tangente a la trayectoria. Detrás vale cero. A la izquierda, con el volante a 30°, la interior se orienta unos 33,55° y la exterior unos 27,08°.
- 260–261. La raíz calcula la longitud del vector local. Se multiplica por el avance con signo. Una rueda de radio 0,45 que recorre 0,90 unidades gira 2 radianes. `fmod` evita acumular vueltas indefinidamente.

### Establecer la transformación del coche

[Objects.cpp · líneas 265–271](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L265-L271)

```cpp
glm::mat4 TPrimitiva::MatrizCoche() const
{
    // (tx, ty, tz) es el centro del eje trasero. El modelo empieza en el delantero.
    glm::mat4 modelo = glm::translate(glm::mat4(1.0f), glm::vec3(tx, ty, tz));
    modelo = glm::rotate(modelo, glm::radians(ry), glm::vec3(0, 1, 0));
    return glm::translate(modelo, glm::vec3(0, 0, distanciaEjes));
}
```

- El origen del modelo está en el eje delantero. Primero se corrige ese origen, después se gira y finalmente se coloca el eje trasero en el mundo. Esta misma matriz sirve a la carrocería, a las ruedas y a la cámara.

### Heredar el giro una vez

[Objects.cpp · líneas 410–419](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L410-L419)

```cpp
for (int i = 0; i < 4; ++i) {
    modelMatrix = glm::translate(coche, ruedas[i]);
    modelMatrix = glm::rotate(modelMatrix, direccion[i], glm::vec3(0, 1, 0));
    modelMatrix = glm::rotate(modelMatrix, rodadura[i], glm::vec3(1, 0, 0));
    if (ruedas[i].x > 0)
        modelMatrix = glm::rotate(modelMatrix, glm::radians(180.0f), glm::vec3(0, 0, 1));

    modelViewMatrix = escena.viewMatrix * modelMatrix;
    glUniformMatrix4fv(escena.uMVMatrixLocation, 1, GL_FALSE, glm::value_ptr(modelViewMatrix));
    glDrawArrays(GL_TRIANGLES, 0, num_vertices1);
```

- 411–415. Se parte de `coche`, se coloca la rueda y se añaden orientación local en Y y rodamiento en X. El giro fijo en Z adapta una de las caras del modelo al lado opuesto.
- 417–419. Se antepone la vista, se sube la matriz y se dibuja. Reaplicar `ry` a la rueda duplicaría la rotación que ya contiene `coche`.

### Personalizar cada carrocería

[Objects.cpp · líneas 916–922](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L916-L922)

```cpp
for (int i = 0; i < escena.num_cars; ++i) {
    GLUI_Rollout *color = new GLUI_Rollout(panel0, i == 0 ? "Color coche 1" : "Color coche 2", false);
    for (int c = 0; c < 3; ++c) {
        GLUI_Spinner *rgb = new GLUI_Spinner(color, canales[c], &escena.cars[i]->colores[0][c]);
        rgb->set_float_limits(0, 1);
    }
}
```

- El índice `i` elige coche y `c` el canal RGB. El control escribe directamente en `colores[0][c]` entre 0 y 1. La carrocería usa ese color y la rueda usa `colores[1]`. Para cambiar el modelo habría que revisar las rutas en 232–233, los ejes, los centros y el radio en 43–48.

> **Prueba práctica**<br>
> En Aérea, oculta la carrocería y gira parado. Luego mantén arriba y una flecha lateral. Retrocede conservando el ángulo. Evita obstáculos porque la escena carece de colisiones.

**Pregunta de examen**<br>
¿Por qué no basta con sumar grados a ry al pulsar una flecha lateral?

<details>
<summary>Ver respuesta razonada</summary>

La dirección fija la curvatura. El giro del chasis depende además de lo que se ha recorrido. Sumar grados directamente permitiría que el coche pivotara en parado.

</details>

[Volver al índice](#indice)

<a id="tema-3"></a>

## 1.3 · Cámara libre, aérea y de seguimiento

Las cámaras que siguen al conductor necesitan el centro del vehículo y la dirección hacia la que mira. Ambos salen de su matriz Model.

### Elegir la cámara

[Objects.cpp · líneas 924–928](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L924-L928)

```cpp
GLUI_Panel *panelVista = new GLUI_Panel(glui, "Camara y proyeccion");
GLUI_Listbox *camara = new GLUI_Listbox(panelVista, "Camara", &escena.camara, CAMARA_ID, controlCallback);
camara->add_item(LIBRE, "Libre");
camara->add_item(AEREA, "Aerea");
camara->add_item(SEGUIMIENTO, "Seguimiento");
```

- La lista escribe en `escena.camara`. `CAMARA_ID`, líneas 1089–1099, elige el primer coche si se solicita seguimiento o vista aérea sin selección. Si no existen coches, mantiene la cámara libre.

### Construir la vista con lookAt

[Objects.cpp · líneas 667–683](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L667-L683)

```cpp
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
```

- 667–670. El eje vertical del mundo es +Y. En la vista cenital se utiliza −Z como arriba de pantalla. `GetCar` busca el ID y se comprueba el puntero antes de acceder al coche.
- 671–673. `centro` es un punto con W igual a 1, por lo que incluye la traslación. La columna 2 de la matriz da la dirección local +Z transformada, sin sumar la posición.
- 674–677. `lookAt(ojo, objetivo, arriba)` sitúa la cámara aérea 22 unidades encima. La de seguimiento se coloca 9 detrás y 4 arriba, y mira un poco por delante del centro.
- 681–683. Las dos usan perspectiva de 50°. El plano cercano en seguimiento está a 5,8 para recortar geometría muy próxima. El retorno evita aplicar después los ajustes de la vista libre.

### Girar y hacer zoom desde el encuadre actual

[Objects.cpp · líneas 707–715](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L707-L715)

```cpp
const float zoom = glm::clamp(scale, 5.0f, 800.0f) / 100.0f;
projectionMatrix = glm::scale(glm::mat4(1.0f), glm::vec3(zoom, zoom, 1)) * projectionMatrix;

// R * T lleva el ojo al origen antes de girar. Así la cámara gira sobre sí misma.
viewMatrix = glm::scale(glm::mat4(1.0f), glm::vec3(1, 1, view_scale_z));
viewMatrix *= glm::make_mat4(view_rotate);
viewMatrix = glm::translate(viewMatrix, desplazamiento);
viewMatrix *= glm::lookAt(glm::vec3(0), -vistas[vista].desde, vista == PLANTA ? norte : vertical);
viewMatrix = glm::translate(viewMatrix, glm::vec3(0, -5, 0));
```

- 707–708. Se convierte el porcentaje en un factor de zoom entre 0,05 y 8. La escala multiplica la proyección por la izquierda, así que actúa después de proyectar. Solo amplía X e Y. El centro (0, 0) queda fijo. Al pasar del 100 % al 200 %, un detalle situado 20 píxeles a la derecha del centro pasa a estar a 40.
- 714–715. Se ajusta la altura y se orienta la vista inicial. En planta se usa el norte como dirección superior. La posición de los modelos se conserva.
- 711–713. GLM añade cada matriz por la derecha. El producto es `S_z · R · T`. La traslación T lleva al observador al origen antes de que R cambie la dirección de la mirada. La escala Z se aplica al final.
- Prueba mental. En coordenadas de la vista inicial, si el ojo está en (0, 0, 190), T resta 190 en Z. R recibe (0, 0, 0), que sigue en el origen para cualquier ángulo. En el orden `T · R` se giraba la escena alrededor del centro y se percibía una órbita.
- Compara `glm::inverse(viewMatrix)[3]` antes y después del giro con el botón izquierdo. Sus tres primeras componentes indican la posición del observador y deben coincidir salvo pequeños errores de redondeo. Con el botón central cambia la posición del observador para conservar el punto de mira, como se explica en el 1.6.

> **Prueba práctica**<br>
> Con Seguimiento, cambia de coche en el panel y conduce en curva. En Aérea comprueba que la dirección norte de la pantalla permanece fija.

**Pregunta de examen**<br>
¿Por qué se estropea una cámara cenital si se usa +Y como arriba?

<details>
<summary>Ver respuesta razonada</summary>

La mirada apunta a −Y. El producto vectorial entre vectores paralelos o antiparalelos da cero y no permite obtener el eje lateral. Se elige un vector perpendicular, como −Z.

</details>

[Volver al índice](#indice)

<a id="tema-4"></a>

## 1.4 · Seleccionar un coche con stencil

El color muestra la escena al usuario. El stencil guarda un número por píxel para que el programa sepa qué coche se dibujó allí. El valor cero representa una zona sin coche.

### Reservar los búferes

[main.cpp · línea 168](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/main.cpp#L168)

```cpp
glutInitDisplayMode( GLUT_RGBA | GLUT_DOUBLE | GLUT_DEPTH | GLUT_STENCIL );
```

- `GLUT_DOUBLE` permite preparar la siguiente imagen mientras se muestra la anterior. `GLUT_DEPTH` permite comparar distancias. `GLUT_STENCIL` reserva espacio para los identificadores. Se pide una muestra por píxel para la lectura. Al empezar cada imagen, `Objects.cpp`, línea 757, borra los tres búferes.

### Distinguir un clic de un arrastre

[Objects.cpp · líneas 1246–1250](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L1246-L1250)

```cpp
} else if (button_state == GLUT_UP && button == botonVista) {
    botonVista = -1;
    if (button == GLUT_LEFT_BUTTON && modificadoresVista == 0 && !movioVista &&
        x == escena.last_x && y == escena.last_y)
        escena.Pick3D(x, y);
```

- Al soltar el mismo botón se termina el gesto. Solo se llama a `Pick3D` si era el izquierdo, no había modificadores ni desplazamiento y la posición coincide. `movioVista` impide confundir con un clic un arrastre que regresó al origen.

### Convertir las coordenadas

[Objects.cpp · líneas 796–807](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L796-L807)

```cpp
void __fastcall TEscena::Pick3D(int mouse_x, int mouse_y)
{
    GLint vp[4];
    glGetIntegerv(GL_VIEWPORT, vp);
    // GLUT cuenta desde arriba. El viewport ya incluye los márgenes de GLUI.
    const int y = glutGet(GLUT_WINDOW_HEIGHT) - 1 - mouse_y;
    if (mouse_x < vp[0] || mouse_x >= vp[0] + vp[2] || y < vp[1] || y >= vp[1] + vp[3])
        return;
    clicX = mouse_x;
    clicY = y;
    glutPostRedisplay();
}
```

- 798–799. `GL_VIEWPORT` devuelve X, Y, anchura y altura del rectángulo de dibujo. Sus dos primeros valores pueden ser distintos de cero por los paneles.
- 801. GLUT cuenta filas desde arriba y OpenGL desde abajo. En una ventana de 800 píxeles, el clic (250, 199) corresponde a (250, 600). El −1 convierte la fila superior en 799.
- 802–803. Para un viewport (20, 80, 900, 700) se admiten 20 ≤ X < 920 y 80 ≤ Y < 780. El ejemplo entra. Un clic con Y de OpenGL igual a 50 se descarta. La lectura usa coordenadas de ventana, así que no se vuelven a restar los márgenes.
- 804–806. Se guarda la petición para el siguiente dibujo y se solicita el repintado. `clicX = -1` significa que no hay lectura pendiente.

### Escribir el ID visible

[Objects.cpp · líneas 624–632](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L624-L632)

```cpp
// El fondo conserva el ID 0. Solo se escribe el ID si pasa la profundidad.
glEnable(GL_STENCIL_TEST);
glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE);
for (int i = 0; i < num_cars; ++i) {
    const int id = cars[i]->ID;
    glStencilFunc(GL_ALWAYS, id, 0xFF);
    glUniform1i(uSombreadoLocation, id == seleccion && estiloComic ? CEL : sombreado);
    cars[i]->Render(seleccion, reflejo);
}
```

- La ciudad se dibujó antes, en 777. En el bucle, cada coche lleva su propio ID, asignado en 834 y 838. Las ruedas y la chapa se dibujan dentro de la misma llamada y heredan ese ID.
- 625–626. Los parámetros de `glStencilOp` dicen qué hacer al fallar stencil, al fallar profundidad y al superar ambas pruebas. Los dos `KEEP` conservan el valor. `REPLACE` escribe la referencia del coche.
- 629. `GL_ALWAYS` deja pasar la prueba de stencil. `0xFF` incluye los ocho bits bajos. Con la profundidad activa, un coche detrás de una fachada falla la prueba de profundidad y deja el ID inicial.
- 630–631. La condición elige CEL solo para el seleccionado si está activo el efecto. El resto recibe el modo general. Este cambio de color se puede quitar sin alterar los identificadores.

### Dibujar el marcador

[Objects.cpp · líneas 635–645](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L635-L645)

```cpp
glStencilOp(GL_KEEP, GL_KEEP, GL_KEEP);
TPrimitiva *elegido = GetCar(seleccion);
if (elegido) {
    glStencilFunc(GL_EQUAL, 0, 0xFF);
    glDepthMask(GL_FALSE);
    glUniform1i(uSombreadoLocation, CONTORNO);
    elegido->Render(seleccion, reflejo);
    glDepthMask(GL_TRUE);
}
glDisable(GL_STENCIL_TEST);
glUniform1i(uSombreadoLocation, sombreado);
```

- 635–638. Se conserva el stencil en los tres casos y se permite dibujar solo donde vale cero. Así la segunda pasada respeta tanto el interior del seleccionado como los demás coches.
- 639–642. Se suspende la escritura de profundidad. Si estaba activa, la comparación de profundidad sigue funcionando. La pasada CONTORNO expande la silueta y pinta negro. Después se vuelve a permitir escribir profundidad.
- 644–645. Se desactiva stencil y se recupera el sombreado general. En 1.17 se explica el desplazamiento del shader. El borde exterior es decorativo y conserva el ID cero.

### Leer exactamente un píxel

[Objects.cpp · líneas 784–792](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L784-L792)

```cpp
if (clicX >= 0) {
    GLubyte id = 0;
    glReadPixels(clicX, clicY, 1, 1, GL_STENCIL_INDEX, GL_UNSIGNED_BYTE, &id);
    clicX = -1;
    gui.sel = GetCar(id) ? id : 0;
    gui.ControlCallback(SEL_ID);
    glutPostRedisplay();
}
glutSwapBuffers();
```

- 784–787. Con un clic pendiente se lee un rectángulo de 1 × 1 antes de intercambiar los búferes. `GL_STENCIL_INDEX` elige el dato, `GL_UNSIGNED_BYTE` el formato de salida. Se consume el clic una sola vez.
- 788–792. Se valida el ID con `GetCar`. Un ID inexistente se convierte en cero. Se llama al mismo controlador que usa el panel y se solicita otro dibujo para ver la nueva selección.

### Sincronizar las dos formas de seleccionar

[Objects.cpp · líneas 1101–1108](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L1101-L1108)

```cpp
case SEL_ID: {
    escena.seleccion = sel;
    if (!sel)
        escena.camara = LIBRE;
    glui->sync_live();
    ActualizarControlesVista();
    break;
}
```

- El grupo de botones, 906–912, comparte `gui.sel`. `SEL_ID` copia ese valor a la escena, devuelve la cámara a libre si se pulsa el fondo, sincroniza GLUI y revisa qué controles deben estar disponibles.

> **Prueba práctica**<br>
> En planta, pulsa ambos coches y el fondo. Repite con otro tamaño de ventana. Prueba después a arrastrar sin cambiar de selección y a pulsar una rueda con la carrocería oculta.

**Pregunta de examen**<br>
Dos coches se superponen. ¿Cómo sabe la aplicación cuál seleccionar?

<details>
<summary>Ver respuesta razonada</summary>

Con Z Buffer activo, solo los fragmentos que superan la prueba de profundidad sustituyen el ID. Al final se lee el del visible. Si se desactiva la prueba, la superposición depende del orden de dibujo.

</details>

[Volver al índice](#indice)

<a id="tema-5"></a>

## 1.5 · Doce vistas y tres familias de proyección

La dirección de observación y la forma de proyectar son decisiones distintas. Una misma orientación puede servir para una vista frontal en perspectiva y para un alzado ortográfico.

### Definir las direcciones globales

[Objects.cpp · líneas 57–70](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L57-L70)

```cpp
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
```

- 58–60. En las perspectivas frontal, angular horizontal y elevada, uno, dos o tres ejes globales tienen componente en la dirección de la mirada. De ahí salen los puntos de fuga de referencia.
- 61–63. Planta, alzado y perfil miran desde +Y, +Z y +X. 64–66. En las axonometrías se igualan tres, dos o ninguna de las magnitudes de la dirección para producir las reducciones isométrica, dimétrica y trimétrica.
- 67–69. Las oblicuas comparten el frente. Las distingue una cizalla en la proyección. El selector de 930–941 conserva el orden de esta tabla. El cambio de vista reinicia los ajustes manuales en 1074–1087.

### Elegir perspectiva o proyección paralela

[Objects.cpp · líneas 686–693](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L686-L693)

```cpp
glm::vec3 desplazamiento = glm::make_vec3(view_position);
if (vista <= ANGULAR_ELEVADA) {
    desplazamiento.z -= DistanciaLibre(xy_aspect);
    projectionMatrix = glm::perspective(glm::radians(45.0f), xy_aspect, 0.1f, 1000.0f);
} else {
    // Ajustar el encuadre a las tres manzanas por lado y al área útil de GLUI.
    float semialto = glm::max(58.0f, 78.0f / xy_aspect);
    glm::mat4 cizalla(1.0f);
```

- 687–689. Las tres primeras vistas usan perspectiva de 45°. Se modifica la distancia para encuadrar la ciudad y se conserva la relación de aspecto. Los planos cercano y lejano limitan el volumen visible.
- 692–693. Para las demás se calcula un semialto y se inicializa la cizalla a identidad. Así las vistas principales y axonométricas pasan directamente a `ortho`.

### Proyectar la profundidad sobre X e Y

[Objects.cpp · líneas 694–705](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L694-L705)

```cpp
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
```

- 695–696. Caballera utiliza 45° y k = 1. Cabinet usa 45° y k = 0,5. En la general, los dos valores proceden del panel. Se convierten grados en radianes antes de usar seno y coseno.
- 699–700. GLM indexa por columna y después por fila. Estas entradas suman a X e Y las cantidades `−Z · k · cos(ángulo)` y `−Z · k · sin(ángulo)`. Un segmento de profundidad 10 proyecta una longitud de 5 en Cabinet antes de la escala ortográfica.
- 704–705. `ortho · cizalla` aplica la cizalla primero. La anchura se obtiene a partir del semialto y la relación de aspecto. El zoom se aplica en 707–708, una vez incorporada la cizalla.

### Verificar con el cubo

[Objects.cpp · líneas 735–749](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L735-L749)

```cpp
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
```

- `RenderReferencia` guarda el estado de profundidad en 734, superpone las aristas y usa `u_Referencia` para mostrar colores fijos. Cada eje consume ocho vértices, cuatro segmentos. Al terminar restablece el grosor, la normal, el uniform y la profundidad.

> **Prueba práctica**<br>
> Activa el cubo. Compara los grupos de aristas que convergen en las perspectivas y la longitud de las aristas azules en Cabinet y caballera.

**Pregunta de examen**<br>
¿Qué matrices cambiarías para obtener una vista isométrica?

<details>
<summary>Ver respuesta razonada</summary>

Usaría una vista orientada desde (1, 1, 1) y una proyección ortográfica. Mantendría las matrices Model para conservar la disposición relativa de la ciudad y los coches.

</details>

[Volver al índice](#indice)

<a id="tema-6"></a>

## 1.6 · Controlar la cámara con el ratón

En «Libre», activa «Permitir Movimiento». El botón izquierdo gira desde la posición del observador. El central orbita alrededor de un punto delante de la cámara. Mayús desplaza la vista con ambos botones.

### Reconocer el gesto al pulsar

[Objects.cpp · líneas 1236–1245](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L1236-L1245)

```cpp
if (button_state == GLUT_DOWN && (button == 3 || button == 4))
    return ZoomLibre(button == 3 ? 1.2f : 1.0f / 1.2f);
if (button_state == GLUT_DOWN && botonVista < 0 &&
    (button == GLUT_LEFT_BUTTON || button == GLUT_MIDDLE_BUTTON || button == GLUT_RIGHT_BUTTON)) {
    botonVista = button;
    // GLUT entrega los modificadores al pulsar el botón.
    modificadoresVista = glutGetModifiers();
    movioVista = false;
    escena.last_x = x;
    escena.last_y = y;
```

- 1236–1237. Algunas versiones de GLUT envían el giro de la rueda como botones 3 y 4. Se procesa solo la pulsación para que cada paso se cuente una vez. La versión de Windows de la práctica recibe la rueda también por la vía explicada más adelante.
- 1238–1245. Se guarda un único botón, las teclas modificadoras y la posición inicial. `movioVista` empieza a falso. Al soltar, solo un clic izquierdo sin movimiento puede seleccionar un coche, como en el 1.4. `main.cpp`, 185–186, conecta Mouse y Motion con GLUT.

### Medir el desplazamiento

[Objects.cpp · líneas 1156–1166](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L1156-L1166)

```cpp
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
```

- 1156–1161. La resta con la posición anterior da un incremento. Se guarda la nueva posición para evitar que el siguiente evento vuelva a incluir el mismo desplazamiento.
- 1163–1166. El primer movimiento anula el clic incluso si la cámara está en seguimiento. Solo se modifica manualmente la vista libre con movimiento permitido. En 1168–1173 se detiene la inercia del control conservando su matriz.

### Decidir entre zoom y escala en profundidad

[Objects.cpp · líneas 1175–1184](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L1175-L1184)

```cpp
const bool central = botonVista == GLUT_MIDDLE_BUTTON;
const bool ctrl = (modificadoresVista & GLUT_ACTIVE_CTRL) != 0;
const bool ejeZ = ctrl && !central;
if (botonVista == GLUT_RIGHT_BUTTON || (central && ctrl)) {
    const float factor = std::exp(-0.01f * dy);
    if (ejeZ)
        escena.view_scale_z = glm::clamp(escena.view_scale_z * factor, 0.2f, 5.0f);
    else
        return ZoomLibre(factor);
} else if (modificadoresVista & GLUT_ACTIVE_SHIFT) {
```

- 1175–1178. Ctrl y el botón central activan el zoom continuo. El botón derecho conserva su función original. Con Ctrl y el derecho, `ejeZ` es verdadero y solo se escala la profundidad.
- 1179–1183. El factor exponencial es positivo. Con `dy = −10` vale aproximadamente 1,105. Deshacer el movimiento aplica el factor inverso.

### Compartir el zoom entre la rueda y el arrastre

[Objects.cpp · líneas 863–870](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L863-L870)

```cpp
static void ZoomLibre(float factor)
{
    if (!gui.glui2 || !gui.enable_panel2 || escena.camara != LIBRE)
        return;
    escena.scale = glm::clamp(escena.scale * factor, 5.0f, 800.0f);
    gui.glui2->sync_live();
    glutPostRedisplay();
}
```

- Se comprueba que existe el panel, que permite el movimiento y que la cámara es libre. `clamp` limita el porcentaje al intervalo de 5 a 800. Se sincroniza GLUI y se solicita un nuevo fotograma. En 707–708 la escala de la proyección mantiene fijo el centro de la imagen.

### Recibir la rueda en Windows

[Objects.cpp · líneas 874–884](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L874-L884)

```cpp
static WNDPROC ventanaGLUT;
static LRESULT CALLBACK Rueda(HWND ventana, UINT mensaje, WPARAM w, LPARAM l)
{
    if (mensaje == WM_MOUSEWHEEL) {
        POINT p = { (short)LOWORD(l), (short)HIWORD(l) };
        if (WindowFromPoint(p) == ventana)
            ZoomLibre(std::pow(1.2f, GET_WHEEL_DELTA_WPARAM(w) / float(WHEEL_DELTA)));
        return 0;
    }
    return CallWindowProc(ventanaGLUT, ventana, mensaje, w, l);
}
```

- El GLUT clásico carece de una función específica para la rueda. En 895–897 se registra `Rueda` en la ventana principal y se guarda el procedimiento de GLUT. `CallWindowProc` le devuelve los demás mensajes.
- Con `WM_MOUSEWHEEL` se obtiene la posición en pantalla y se verifica que el puntero esté sobre la escena. Un paso adelante da `1,2` y uno atrás `1 / 1,2`. El exponente admite pasos parciales. El retorno evita aplicar dos veces el mismo evento.

### Desplazar el punto de mira con Mayús

[Objects.cpp · líneas 1189–1199](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L1189-L1199)

```cpp
float distancia = 1.0f;
if (escena.vista <= ANGULAR_ELEVADA)
    distancia = central ? DistanciaLibre(escena.xy_aspect) * escena.view_scale_z
                        : glm::max(1.0f, std::fabs(escena.viewMatrix[3][2]));
const float unidades = 2.0f * distancia / (viewport[3] * escena.projectionMatrix[1][1]);
// Pasar el arrastre de los ejes de pantalla a los de la vista inicial.
const glm::vec3 delta = ejeZ ? glm::vec3(0, 0, -dy / escena.view_scale_z) : glm::vec3(dx, -dy, 0);
const glm::mat3 giro(glm::make_mat4(escena.view_rotate));
const glm::vec3 paso = glm::transpose(giro) * delta * unidades;
for (int i = 0; i < 3; ++i)
    escena.view_position[i] += paso[i];
```

- 1189–1193. En perspectiva, el botón central usa la distancia de órbita ajustada por la escala Z. El izquierdo usa la profundidad del origen. En proyección paralela el tamaño en pantalla es independiente de la distancia.
- 1194–1195. El arrastre se expresa en los ejes de la pantalla. Se invierte Y porque el ratón cuenta hacia abajo. Con Mayús + Ctrl e izquierdo, solo se modifica Z para avanzar o retroceder en perspectiva.
- 1196–1199. La traspuesta de una rotación es su inversa. Convierte el desplazamiento a los ejes de la vista inicial. Al dibujar, el giro lo devuelve a la dirección del arrastre. Tras girar 90°, un arrastre horizontal sigue desplazando la imagen horizontalmente.

### Elegir los ejes de giro

[Objects.cpp · líneas 1202–1218](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L1202-L1218)

```cpp
const float paso = glm::radians(!central && !ejeZ && escena.vista <= ANGULAR_ELEVADA ? 0.08f : 0.35f);
const glm::mat4 anterior = glm::make_mat4(escena.view_rotate);
glm::mat4 giro(1.0f);
if (ejeZ) {
    giro = glm::rotate(giro, dx * paso, glm::vec3(0, 0, 1));
} else {
    glm::vec3 vertical(0, 1, 0);
    if (central) {
        // Orbitar en horizontal alrededor de la vertical del mundo.
        escena.ActualizarCamara();
        vertical = glm::vec3(escena.viewMatrix[1]);
        vertical.z /= escena.view_scale_z;
    }
    giro = glm::rotate(giro, dy * paso, glm::vec3(1, 0, 0));
    giro = glm::rotate(giro, dx * paso, vertical);
}
giro *= anterior;
```

- 1202–1206. El giro izquierdo en perspectiva usa 0,08° por píxel. Los demás usan 0,35°. Se guarda la orientación anterior y se inicia la nueva rotación con la identidad. Ctrl e izquierdo giran sobre Z.
- 1208–1214. El izquierdo usa la vertical de la cámara. El central usa la vertical del mundo. En GLM, la columna 1 expresa el eje Y del mundo en coordenadas de vista. Dividir Z por su escala elimina la deformación de ese eje.
- 1215–1218. El movimiento vertical inclina la mirada alrededor del eje X de la cámara. El horizontal gira alrededor de la vertical elegida. Se combina el cambio con la orientación anterior.

### Orbitar sin perder el punto de mira

[Objects.cpp · líneas 1219–1229](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L1219-L1229)

```cpp
    if (central && escena.vista <= ANGULAR_ELEVADA) {
        // Compensar el giro para mantener el punto de mira en el centro.
        const float distancia = DistanciaLibre(escena.xy_aspect);
        for (int i = 0; i < 3; ++i)
            escena.view_position[i] += distancia * (anterior[i][2] - giro[i][2]);
    }
    memcpy(escena.view_rotate, glm::value_ptr(giro), sizeof(escena.view_rotate));
}

glui2->sync_live();
glutPostRedisplay();
```

- 1219–1221. Solo se compensa la posición con el botón central en perspectiva. `DistanciaLibre`, líneas 658–661, devuelve el mismo radio usado para encuadrar la ciudad en la línea 688. En proyección paralela se gira alrededor del centro del plano de referencia.
- 1222–1223. En GLM el primer índice es la columna. Los tres valores `[i][2]` forman la fila Z de la rotación, que señala hacia atrás. La diferencia de direcciones multiplicada por el radio corrige la traslación de la vista. Así la cámara describe un arco mientras el punto de mira permanece centrado.
- 1225–1229. Se guarda la orientación, se sincroniza el panel y se redibuja. El punto de mira es geométrico. Mayús y el botón central permiten desplazarlo. Hacer clic en un coche solo cambia la selección.

> **Prueba práctica**<br>
> En «Angular elevada», orbita con el central. Desplaza la vista con Mayús y el central, gira la rueda y vuelve a orbitar. Prueba después el botón izquierdo. «Resetear Posicion» recupera la vista inicial.

**Pregunta de examen**<br>
¿Qué diferencia hay entre mirar alrededor y orbitar?

<details>
<summary>Ver respuesta razonada</summary>

Al mirar alrededor se conserva la posición del observador y cambia la dirección. Al orbitar se conserva el punto de mira y cambia la posición del observador. Quitar la compensación de 1222–1223 haría que en perspectiva ambos giros dejaran fijo al observador.

</details>

[Volver al índice](#indice)

<a id="tema-7"></a>

## 1.7 · Descartar caras posteriores

El culling evita rasterizar triángulos orientados de espaldas al observador. Configurar qué cara se descarta y activar el descarte son operaciones independientes.

### Configurar una vez

[Objects.cpp · línea 504](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L504)

```cpp
glCullFace(GL_BACK);
```

- `GL_BACK` identifica las caras posteriores. Esta política queda guardada en el contexto. `TEscena` inicializa `culling` a cero en 447.

### Enlazar el control

[Objects.cpp · línea 959](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L959)

```cpp
new GLUI_Checkbox(obj_panel, "Culling", &escena.culling);
```

- El argumento `&escena.culling` es la dirección del entero que GLUI modifica al marcar o desmarcar la casilla. Este caso no necesita un controlador adicional.

### Aplicar antes de dibujar

[Objects.cpp · líneas 759–760](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L759-L760)

```cpp
if (culling) glEnable(GL_CULL_FACE);
else glDisable(GL_CULL_FACE);
```

- Si el entero es distinto de cero, `glEnable` activa el estado. `glDisable` lo desactiva en el siguiente fotograma si se desmarca la casilla. Omitir el segundo camino dejaría el descarte activado.

### Por qué se nota poco en un sólido cerrado

Con la profundidad activa, las caras frontales suelen tapar las posteriores. El modo alámbrico deja ver muchas más aristas de las caras de detrás. El descarte depende del orden proyectado de los vértices, que se define en el 1.8.

> **Prueba práctica**<br>
> Desactiva «Estilo comic», elige Alámbrico y alterna Culling. Fíjate en las aristas traseras de la caja del Ford.

**Pregunta de examen**<br>
¿Basta con llamar a glCullFace(GL_BACK)?

<details>
<summary>Ver respuesta razonada</summary>

Hay que activar también GL_CULL_FACE. Una función elige el grupo de caras y la otra habilita la operación.

</details>

[Volver al índice](#indice)

<a id="tema-8"></a>

## 1.8 · Elegir la cara frontal

OpenGL clasifica el sentido en que recorremos los tres vértices proyectados. Esa clasificación permite decidir qué triángulos sobreviven al descarte.

### Guardar la convención

[Objects.cpp · líneas 951–953](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L951-L953)

```cpp
GLUI_Listbox *frontal = new GLUI_Listbox(obj_panel, "Frontal", &escena.caraFrontal);
frontal->add_item(GL_CCW, "Antihorario (CCW)");
frontal->add_item(GL_CW, "Horario (CW)");
```

- La lista escribe directamente una constante OpenGL en `caraFrontal`. `GL_CCW` representa el sentido antihorario inicial. `GL_CW` representa el horario. El orden de los datos almacenados en el modelo se mantiene.

### Interpretar el triángulo

[Objects.cpp · línea 763](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L763)

```cpp
glFrontFace(caraFrontal);
```

- `glFrontFace` establece qué recorrido es frontal. Con el descarte posterior del 1.7, cambiar la convención invierte qué triángulos se excluyen.

### Haz la cuenta

En coordenadas de ventana con Y hacia arriba, A(0,0), B(1,0) y C(0,1) dan un área orientada positiva. A, B, C es antihorario. Si intercambias B y C, el signo cambia. Una escala negativa en un eje también puede invertir el orden proyectado.

> **Prueba práctica**<br>
> Activa Culling y alterna Frontal. Repite con Culling apagado. El cambio será difícil de apreciar en esta escena cuando se dibujen las dos caras.

**Pregunta de examen**<br>
¿Cambiar glFrontFace invierte las normales de iluminación?

<details>
<summary>Ver respuesta razonada</summary>

No. Cambia la clasificación de las caras. Las normales son atributos que el shader recibe por separado.

</details>

[Volver al índice](#indice)

<a id="tema-9"></a>

## 1.9 · Dibujar sólido, alámbrico o puntos

La misma malla triangular puede mostrarse de tres maneras. La decisión se toma al convertir los triángulos en fragmentos.

### Relacionar texto y constantes

[Objects.cpp · líneas 947–950](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L947-L950)

```cpp
GLUI_Listbox *modo = new GLUI_Listbox(obj_panel, "Modo", &escena.modoDibujo);
modo->add_item(GL_FILL, "Solido");
modo->add_item(GL_LINE, "Alambrico");
modo->add_item(GL_POINT, "Puntos");
```

- La lista guarda en `modoDibujo` el valor asociado a la opción. `GL_FILL` rellena, `GL_LINE` rasteriza las aristas y `GL_POINT` marca los vértices. La línea 443 deja seleccionado el relleno al arrancar.

### Cambiar la rasterización

[Objects.cpp · línea 764](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L764)

```cpp
glPolygonMode(GL_FRONT_AND_BACK, modoDibujo);
```

- `GL_FRONT_AND_BACK` aplica la elección a ambos lados de los polígonos que llegan a esta etapa. Culling y profundidad siguen dependiendo de sus propios controles.

### Conservar la topología

[Objects.cpp · línea 374](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L374)

```cpp
glDrawArrays(GL_TRIANGLES, 0, num_vertices0);
```

- La llamada sigue recibiendo grupos de tres vértices. Sustituir aquí `GL_TRIANGLES` por `GL_LINES` los agruparía por parejas consecutivas y no reconstruiría los tres bordes de cada triángulo.

> **Prueba práctica**<br>
> Con Seguimiento, compara el detalle de una llanta en los tres modos. En puntos o líneas, el clic de selección solo alcanza fragmentos realmente dibujados.

**Pregunta de examen**<br>
¿Qué habría que cargar de nuevo al pasar de sólido a alámbrico?

<details>
<summary>Ver respuesta razonada</summary>

Nada. Los vértices y las caras siguen en la misma malla. Basta cambiar glPolygonMode antes del dibujo.

</details>

[Volver al índice](#indice)

<a id="tema-10"></a>

## 1.10 · Resolver qué superficie queda delante

El búfer de profundidad almacena una distancia proyectada por píxel. En la configuración habitual de esta práctica, un valor menor corresponde a una superficie más próxima.

### Elegir la comparación

[Objects.cpp · línea 505](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L505)

```cpp
glDepthFunc(GL_LESS);
```

- La petición `GLUT_DEPTH` está en `main.cpp`, 168. `GL_LESS` exige que la profundidad entrante sea estrictamente menor que la almacenada. Dos fragmentos a igual profundidad no pasan ambos.

### Controlar la prueba

[Objects.cpp · línea 960](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L960)

```cpp
new GLUI_Checkbox(obj_panel, "Z Buffer", &escena.z_buffer);
```

- La casilla modifica `z_buffer`. En el constructor empieza a 1. El modo de dibujo tiene su propia variable, de modo que se pueden ensayar por separado.

### Empezar con datos limpios

[Objects.cpp · líneas 757–762](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L757-L762)

```cpp
glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_STENCIL_BUFFER_BIT);

if (culling) glEnable(GL_CULL_FACE);
else glDisable(GL_CULL_FACE);
if (z_buffer) glEnable(GL_DEPTH_TEST);
else glDisable(GL_DEPTH_TEST);
```

- 757. Se borran color, profundidad y stencil. El valor de borrado por defecto de profundidad es 1. Si se conservara la imagen anterior, una posición antigua del coche podría tapar la nueva.
- 761–762. Con la prueba activa, un fragmento a 0,3 sustituye a uno a 0,7. Si el de 0,7 llega después, se rechaza. Si se desactiva, el último fragmento dibujado puede tapar el anterior.

### Relación con el contorno

En 639–642, `glDepthMask(GL_FALSE)` suspende las escrituras mientras se pinta el borde. La prueba sigue comparando con la profundidad que había. Desactivar `GL_DEPTH_TEST` también elimina esa comparación.

> **Prueba práctica**<br>
> En seguimiento, alterna Z Buffer en sólido y en alámbrico. Cambia después Culling para aislar las dos operaciones.

**Pregunta de examen**<br>
¿Por qué puede aparecer un coche situado detrás de un edificio al apagar Z Buffer?

<details>
<summary>Ver respuesta razonada</summary>

La ciudad se dibuja antes que los vehículos. Sin comparar profundidades, el coche puede sobrescribir la fachada aunque esté más lejos, y su ID también se escribirá en stencil.

</details>

[Volver al índice](#indice)

<a id="tema-11"></a>

## 1.11 · Calcular el brillo especular

El reflejo cambia al mover la cámara aunque la luz y la superficie permanezcan fijas. Para explicarlo, dibuja la normal N, la dirección L hacia la luz y la dirección V hacia el ojo.

### Poner los vectores en el mismo espacio

[Objects.cpp · líneas 767–768](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L767-L768)

```cpp
glUniformMatrix4fv(uProjectionMatrixLocation, 1, GL_FALSE, glm::value_ptr(projectionMatrix));
glUniformMatrix4fv(uInvVistaLocation, 1, GL_FALSE, glm::value_ptr(glm::inverse(viewMatrix)));
```

- La proyección sirve para reconocer el tipo de cámara. `inverse(viewMatrix)` permite deshacer la transformación de vista. Así la distancia a las luces se calcula en unidades del mundo y no cambia al aplicar zoom.

### Obtener la dirección al observador

[Shaders/Iluminacion.glsl · líneas 12–20](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Shaders/Iluminacion.glsl#L12-L20)

```glsl
vec3 direccionObservador(vec4 vista)
{
    // En proyección paralela la dirección de observación es común a toda la escena.
    vec3 haciaOjo = -vista.xyz;
    if (u_ProjectionMatrix[3][3] == 1.0)
        haciaOjo = vec3(-u_ProjectionMatrix[2][0] / u_ProjectionMatrix[0][0],
                        -u_ProjectionMatrix[2][1] / u_ProjectionMatrix[1][1], 1.0);
    return normalize((u_InvVista * vec4(haciaOjo, 0.0)).xyz);
}
```

- 15. En perspectiva el observador ocupa el origen del espacio de vista. El vector desde el punto hacia el ojo es `−vista.xyz`.
- 16–19. En una proyección paralela los rayos comparten dirección. Se tiene en cuenta la cizalla y se transforma la dirección con W igual a cero para excluir la traslación. La función se comparte con el cristal del 1.15.

### Llevar la posición y la normal al espacio global

[Shaders/Iluminacion.glsl · líneas 28–31](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Shaders/Iluminacion.glsl#L28-L31)

```glsl
vec3 P = (u_InvVista * vista).xyz;
vec3 N = normalize(mat3(u_InvVista) * normal);

vec3 V = direccionObservador(vista);
```

- 28–29. El punto vuelve del espacio de cámara al mundo. Se usa una matriz 3 × 3 para la normal porque una traslación no afecta a una dirección. `normalize` deja longitud uno. Los modelos actuales aplican rotación y llevan la escala de importación en sus vértices. Si introduces escalas no uniformes en Model, revisa la matriz inversa transpuesta de normales.
- 31. `direccionObservador` aplica el mismo cambio de espacio a la dirección al ojo. De este modo se puede comparar con el reflejo calculado en el mundo.

### Evaluar la reflexión

[Shaders/Iluminacion.glsl · líneas 39–45](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Shaders/Iluminacion.glsl#L39-L45)

```glsl
vec3 L = normalize(luz);
float difusa = dot(N, L);
if (difusa > 0.0) {
    float especular = pow(max(dot(reflect(-L, N), V), 0.0), u_Material.z);
    float intensidad = u_Luces[i].w / (1.0 + 0.00025 * d2);
    difusaTotal += intensidad * u_Material.x * difusa;
    brillo += intensidad * u_Material.y * especular;
```

- 39–41. `dot(N, L)` es el coseno entre dos vectores unitarios. Si vale cero o menos, esa luz está detrás de la superficie o en el límite y se omiten sus contribuciones.
- 42. `−L` apunta desde la luz hacia la superficie. `reflect` devuelve el rayo reflejado. El producto con V mide su alineación. `max` elimina valores negativos y `pow` concentra el brillo.
- 43–45. La intensidad se atenúa con la distancia. Se guardan por separado la luz difusa y el brillo para combinarlos después. El exponente y las intensidades relativas salen de 1.14.

### Cálculo rápido

Si el producto entre el reflejo y V vale 0,9, elevarlo a 8 da aproximadamente 0,43. Elevarlo a 72 da 0,00051. Con alineación perfecta ambos dan 1. Un exponente alto estrecha el brillo.

> **Prueba práctica**<br>
> Desactiva «Estilo comic», elige Phong y mueve una sola luz alrededor de la carrocería. Observa el desplazamiento del reflejo.

**Pregunta de examen**<br>
¿Qué dato se necesita para la componente especular que la difusa de Lambert no utiliza?

<details>
<summary>Ver respuesta razonada</summary>

La dirección al observador. Dos observadores pueden ver la misma iluminación difusa y brillos especulares distintos.

</details>

[Volver al índice](#indice)

<a id="tema-12"></a>

## 1.12 · Regular la iluminación ambiental

Este es el ejemplo más corto para aprender el recorrido completo de una variable. La luz ambiental mantiene parte del color base incluso cuando se apagan las tres luces puntuales.

### Declarar el estado de la escena

[Objects.h · líneas 142–144](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.h#L142-L144)

```cpp
glm::vec4 luces[3];  // XYZ en la escena e intensidad en W
int encendida[3];
float ambiente;
```

- `ambiente` es un único decimal compartido por los objetos. `luces` y `encendida` pertenecen a las fuentes puntuales. Esta separación permite apagar esas fuentes y seguir viendo el efecto ambiental.

### Elegir un valor inicial

[Objects.cpp · línea 463](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L463)

```cpp
ambiente = 0.15f;
```

- El constructor asigna 0,15 antes de crear la interfaz. Es el factor con el que empieza la escena. El sufijo `f` indica un literal de tipo float.

### Conectar la interfaz

[Objects.cpp · líneas 969–971](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L969-L971)

```cpp
GLUI_Rollout *panelLuces = new GLUI_Rollout(glui, "Luces", false);
GLUI_Spinner *ambiente = new GLUI_Spinner(panelLuces, "Ambiente", &escena.ambiente);
ambiente->set_float_limits(0, 1);
```

- 969. El panel «Luces» se crea cerrado. 970. El spinner recibe el texto y la dirección de memoria de `escena.ambiente`. GLUI escribe en esa variable al cambiar el control. 971. El rango permitido es de 0 a 1.

### Localizar el parámetro del shader

[Objects.cpp · línea 548](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L548)

```cpp
uAmbienteLocation=shaderProgram->uniform(U_AMBIENTE);
```

- `U_AMBIENTE` equivale a la cadena `"u_Ambiente"` en `Objects.h`, 80. `Program::uniform`, en `Program.cpp`, 69–79, pide a OpenGL la ubicación del parámetro en el programa enlazado. La ubicación es un identificador entero, distinto de la intensidad.

### Enviar el valor actualizado

[Objects.cpp · línea 770](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L770)

```cpp
glUniform1f(uAmbienteLocation, ambiente);
```

- `glUniform1f` envía un único float al programa activo. El primer argumento indica dónde escribir y el segundo contiene el valor actual. Repetirlo en `Render` hace visible el siguiente cambio del control.

### Recibirlo en GLSL

[Shaders/Iluminacion.glsl · línea 9](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Shaders/Iluminacion.glsl#L9)

```glsl
uniform float u_Ambiente;
```

- El tipo y el nombre deben coincidir con la consulta y el envío. El mismo archivo de iluminación se compila para vértices y fragmentos.

### Separar el factor de luz y el brillo

[Shaders/Iluminacion.glsl · línea 53](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Shaders/Iluminacion.glsl#L53)

```glsl
return vec2(u_Ambiente + difusaTotal, brillo);
```

- El primer componente suma ambiente y luz difusa. El segundo contiene el brillo. En `FragmentShader.glsl`, línea 45, el primero multiplica el color de la superficie y el segundo añade un reflejo blanco. En CEL, la línea 51 suma el ambiente al nivel cuantizado.
- Con las tres luces apagadas, `difusaTotal` y `brillo` valen cero. El naranja (0,8, 0,5, 0) con ambiente 0,2 produce (0,16, 0,10, 0). El cubo de referencia evita este cálculo en la línea 25.

> **Prueba práctica**<br>
> Apaga las tres luces. Cambia Ambiente de 0 a 0,2 y después a 1. Con 0 se oscurecen los objetos y con 1 recuperan el color base.

**Pregunta de examen**<br>
El control cambia de valor en pantalla, pero el objeto sigue igual. ¿Qué comprobarías?

<details>
<summary>Ver respuesta razonada</summary>

Seguiría la cadena variable, dirección en el spinner, nombre del uniform, ubicación válida, glUniform1f en cada fotograma y uso efectivo en el shader. Aislaría la prueba apagando el resto de las luces.

</details>

[Volver al índice](#indice)

<a id="tema-13"></a>

## 1.13 · Controlar tres luces puntuales

Cada fuente necesita posición, intensidad y un interruptor. La posición ocupa XYZ. La cuarta componente W se reutiliza como intensidad en este formato de datos.

### Fijar las condiciones iniciales

[Objects.cpp · líneas 464–467](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L464-L467)

```cpp
luces[0] = glm::vec4(-20, 20,  40, 0.8f);
luces[1] = glm::vec4(-35, 55, -40, 0.9f);
luces[2] = glm::vec4( 45, 45,  20, 0.8f);
encendida[0] = encendida[1] = encendida[2] = 1;
```

- Se construyen tres `vec4` con posiciones diferentes e intensidades 0,8, 0,9 y 0,8. Los tres interruptores empiezan encendidos. Aquí W no representa la coordenada homogénea de un punto.

### Generar los controles sin repetirlos

[Objects.cpp · líneas 973–984](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L973-L984)

```cpp
const char *nombres[] = {"Luz 1", "Luz 2", "Luz 3"};
const char *ejes[] = {"X", "Y", "Z"};
for (int i = 0; i < 3; ++i) {
    GLUI_Rollout *luz = new GLUI_Rollout(panelLuces, nombres[i], false);
    new GLUI_Checkbox(luz, "Encendida", &escena.encendida[i]);
    GLUI_Spinner *intensidad = new GLUI_Spinner(luz, "Intensidad", &escena.luces[i].w);
    intensidad->set_float_limits(0, 1);
    for (int eje = 0; eje < 3; ++eje) {
        GLUI_Spinner *pos = new GLUI_Spinner(luz, ejes[eje], &escena.luces[i][eje]);
        pos->set_float_limits(-100, 100);
    }
}
```

- 973–977. El índice exterior selecciona la luz. Cada interruptor se vincula a su propio entero. 978–979. El control de intensidad modifica W entre 0 y 1.
- 980–983. El segundo bucle recorre X, Y y Z. `[i][eje]` selecciona el componente de la luz adecuada. Los límites son −100 y 100. El segundo índice nunca llega a W.

### Preparar los datos para la GPU

[Objects.cpp · líneas 771–774](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L771-L774)

```cpp
glm::vec4 activas[3];
for (int i = 0; i < 3; ++i)
    activas[i] = encendida[i] ? luces[i] : glm::vec4(0.0f);
glUniform4fv(uLucesLocation, 3, glm::value_ptr(activas[0]));
```

- `activas` es una copia temporal. El operador condicional conserva la luz completa o envía un vector cero. Apagar una luz mantiene su posición e intensidad originales para cuando se reactive.
- `glUniform4fv` envía tres vectores de cuatro componentes desde el primer dato. `Objects.h`, 79, identifica el primer elemento del array como `u_Luces[0]`. La declaración de GLSL está en `Iluminacion.glsl`, 10.

### Acumular la aportación de cada fuente

[Shaders/Iluminacion.glsl · líneas 33–45](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Shaders/Iluminacion.glsl#L33-L45)

```glsl
float difusaTotal = 0.0, brillo = 0.0;
for (int i = 0; i < 3; ++i) {
    vec3 luz = u_Luces[i].xyz - P;
    float d2 = dot(luz, luz);
    if (u_Luces[i].w == 0.0 || d2 == 0.0) continue;

    vec3 L = normalize(luz);
    float difusa = dot(N, L);
    if (difusa > 0.0) {
        float especular = pow(max(dot(reflect(-L, N), V), 0.0), u_Material.z);
        float intensidad = u_Luces[i].w / (1.0 + 0.00025 * d2);
        difusaTotal += intensidad * u_Material.x * difusa;
        brillo += intensidad * u_Material.y * especular;
```

- 33–37. Se inicializan dos sumas una vez por punto. Restar posición del punto a posición de la luz da el vector hacia la fuente. Su producto consigo mismo es la distancia al cuadrado. Se saltan luces apagadas y vectores nulos antes de normalizar.
- 39–45. Se calcula cada dirección y se acumulan las componentes. La división por `1 + 0.00025 · d²` atenúa con la distancia. Con d = 0 se omite la luz, y a 40 unidades una intensidad de 0,8 queda en aproximadamente 0,57.
- El ambiente se suma después del bucle. Dentro del bucle se añadiría una vez por fuente.

> **Prueba práctica**<br>
> En planta, apaga dos luces y cambia la X de la tercera. Apágala, reactívala y comprueba que recupera el mismo valor.

**Pregunta de examen**<br>
¿Por qué se calcula d² antes de normalize?

<details>
<summary>Ver respuesta razonada</summary>

Después de normalizar, el vector tiene longitud uno. Su producto escalar consigo mismo ya no contiene la distancia y la atenuación quedaría constante.

</details>

[Volver al índice](#indice)

<a id="tema-14"></a>

## 1.14 · Dar a cada superficie un material

El color base indica qué tono tiene la superficie. El material también controla cuánta luz difusa refleja, cuánto brillo aporta y cómo se concentra. Esas propiedades permiten distinguir objetos del mismo color.

### Elegir tres coeficientes antes de cada dibujo

[Objects.cpp · líneas 277–283](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L277-L283)

```cpp
// Material (difusa, especular, exponente de brillo).
if (tipo == COCHE_ID)
    glUniform3f(escena.uMaterialLocation, 0.90f, 0.85f, 72.0f); // pintura
else if (tipo == FAROLA_ID || tipo == PAPELERA_ID)
    glUniform3f(escena.uMaterialLocation, 0.60f, 1.00f, 36.0f); // metal
else
    glUniform3f(escena.uMaterialLocation, 0.90f, 0.06f, 8.0f);  // mate
```

- 278–279. La carrocería recibe pintura con `kd = 0,90`, `ks = 0,85` y exponente 72. Su brillo se concentra cerca de la dirección reflejada.
- 280–281. Farolas y papeleras comparten metal con 0,60, 1,00 y 36. La contribución especular tiene más peso. 282–283. Las demás superficies de la ciudad usan el acabado mate con 0,90, 0,06 y 8.
- El código se ejecuta en `TPrimitiva::Render`. La ubicación se guarda en `InitGL`, línea 551, y cada objeto envía su propio triplete. Los campos `mat_*` heredados del ejemplo no intervienen en esta ruta.

### Cambiar de material dentro del Ford

[Objects.cpp · líneas 402–405](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L402-L405)

```cpp
if (escena.show_wheels)
{
    glUniform3f(escena.uMaterialLocation, 0.60f, 0.08f, 12.0f); // caucho
    glUniform4fv(escena.uColorLocation, 1, (const GLfloat *) colores[1]);
```

- La carrocería y las ruedas forman parte del mismo objeto. Antes del bucle de ruedas se envía caucho con 0,60, 0,08 y 12. La línea siguiente envía el color de las ruedas. Si se omitiera el cambio, conservarían el último material enviado.

### Recibir el triplete

[Shaders/Iluminacion.glsl · línea 6](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Shaders/Iluminacion.glsl#L6)

```glsl
uniform vec3 u_Material;  // kd, ks y exponente
```

- `glUniform3f` en C++ se corresponde con `vec3` en GLSL. X contiene el coeficiente difuso kd, Y el coeficiente especular ks y Z el exponente. La iluminación ambiental se regula por separado en esta práctica.

### Aplicar el material a las luces

[Shaders/Iluminacion.glsl · líneas 42–45](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Shaders/Iluminacion.glsl#L42-L45)

```glsl
float especular = pow(max(dot(reflect(-L, N), V), 0.0), u_Material.z);
float intensidad = u_Luces[i].w / (1.0 + 0.00025 * d2);
difusaTotal += intensidad * u_Material.x * difusa;
brillo += intensidad * u_Material.y * especular;
```

- 42. El exponente Z controla la anchura del reflejo. 43. La distancia reduce la intensidad disponible. 44. X pondera el término de Lambert. 45. Y pondera la componente especular.
- El resultado general se devuelve en la línea 53 y se combina con el color en `FragmentShader.glsl`, línea 45. Los modos Plano, Gouraud y Phong comparten los coeficientes y difieren en el momento en que calculan la luz. El estilo de cómic agrupa la respuesta en bandas después de calcularla.

### Del material al estilo de cómic del coche seleccionado

En el 1.4, el identificador decide qué coche está seleccionado. En el 1.14 se calculan los términos de luz con la pintura o el caucho. A continuación, el modo CEL del 1.17 redondea su suma a cuatro niveles. Con luz directa 0,60 obtienes 2/3. Si dos materiales caen en la misma banda, puedes distinguirlos mejor desactivando «Estilo comic».

### Cómo demostrar que cambia la reflexión

En una prueba con el mismo triángulo gris, luz y cámara fijas y modo Phong, el canal rojo central fue 182 para pintura, 65 para caucho, 180 para metal y 83 para mate, sobre 255. Son valores de esa prueba. Al cambiar el ángulo se aprecia mejor el ancho del brillo.

> **Prueba práctica**<br>
> Desactiva «Estilo comic» y deja una sola fuente. Mueve la luz delante del coche. Compara los reflejos de una rueda, la chapa, una farola y el pavimento.

**Pregunta de examen**<br>
¿Qué parámetros tocarías para conseguir un reflejo más estrecho, pero menos intenso?

<details>
<summary>Ver respuesta razonada</summary>

Subiría el exponente y bajaría ks. Un exponente alto reduce las direcciones con brillo apreciable. En la alineación perfecta, ks sigue controlando el máximo.

</details>

[Volver al índice](#indice)

<a id="tema-15"></a>

## 1.15 · Texturas de color y coordenadas UV

En el parque se ve tierra con hojas, en la carretera asfalto, en las fachadas estuco blanco y en las ventanas vidrio azulado. Sigue el recorrido de un punto del parque. Las UV indican dónde buscar su color en una imagen. La iluminación indica cómo se ve ese color desde la cámara.

### Qué se prepara en Blender

Cada esquina de un triángulo recibe una pareja (U, V). En el suelo se proyecta desde arriba y en las paredes se usa una dirección horizontal de la fachada y la altura. La imagen se repite cada 6 unidades en el parque y cada 4 en la fachada. En cada tramo de carretera caben 14 repeticiones para que coincidan las juntas.

### Por qué se cortaba el estuco de los soportales

La primera versión seleccionaba paredes casi verticales. En un arco la normal se inclina cada vez más, así que el filtro dejaba parte de la curva sin imagen. Ahora se incluyen las caras de los 32 soportes y los techos del paso. Según el eje dominante de la normal se proyecta sobre el plano más adecuado. En un techo se usan las dos coordenadas horizontales.

### Cómo separar cristal, estuco y marcos

En `piso.3ds` usamos tres intervalos. U ≥ 0 indica estuco. Para el cristal se eligieron paños del mapa de ventanas de Modular Factory Facade de Poly Haven y se restó 1 a U. Así quedan entre −1 y 0. U ≤ −1 mantiene el color de marcos, cubierta y acera. Esta convención de CarGL permite dibujar el edificio de una sola vez. Los tres vértices de cada triángulo deben estar en el mismo intervalo.

### Leer el mapeado que exporta Blender

[load3ds.c · líneas 178–184](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/load3ds.c#L178-L184)

```c
} else if(type == CHUNK_MAPLIST) { /* maplist */
    trimesh->num_uvmap = read_ushort(file);
    trimesh->uvmap = (uvmap_t*)malloc(sizeof(uvmap_t) * trimesh->num_uvmap);
    for(i = 0; i < trimesh->num_uvmap; i++) {
        trimesh->uvmap[i].u = read_float(file);
        trimesh->uvmap[i].v = 1.0 - read_float(file);
    }
```

- El bloque `CHUNK_MAPLIST` contiene un número de pares. Se reserva espacio y se leen dos floats por entrada. U se conserva y V se transforma en `1 − V`. Si la imagen también se invierte al cargarla, comprueba que no se invierta dos veces.

### Entender la memoria de un vértice

[load3ds.c · líneas 362–370](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/load3ds.c#L362-L370)

```c
for(k = 0; k < mesh->trimesh[i].num_face * 3; k++, j += 8) {
    vertex[j + 0] = mesh->trimesh[i].vertex[k].x;
    vertex[j + 1] = mesh->trimesh[i].vertex[k].y;
    vertex[j + 2] = mesh->trimesh[i].vertex[k].z;
    vertex[j + 3] = mesh->trimesh[i].normal[k].x;
    vertex[j + 4] = mesh->trimesh[i].normal[k].y;
    vertex[j + 5] = mesh->trimesh[i].normal[k].z;
    vertex[j + 6] = mesh->trimesh[i].uvmap[k].u;
    vertex[j + 7] = mesh->trimesh[i].uvmap[k].v;
```

- El bucle avanza de ocho en ocho. Los índices 0–2 son posición, 3–5 normal y 6–7 UV. Con floats de cuatro bytes, el primer byte de UV es el 24 y el siguiente vértice comienza en el 32.
- `create_trimesh`, líneas 324–345, reserva valores iniciales a cero y copia UV cuando las encuentra. Que existan dos posiciones en la memoria no demuestra que el modelo tenga un desplegado útil.

### Descodificar cada JPEG en memoria

[Objects.cpp · líneas 475–486](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L475-L486)

```cpp
#define STB_IMAGE_IMPLEMENTATION
#define STBI_ONLY_JPEG
#include "stb_image.h"

static GLuint CargarTextura(const char *ruta)
{
    int ancho, alto, canales;
    unsigned char *imagen = stbi_load(ruta, &ancho, &alto, &canales, STBI_rgb_alpha);
    if (!imagen) {
        std::cerr << "No se pudo cargar " << ruta << std::endl;
        return 0; // Mantener el color del modelo si falta la imagen.
    }
```

- 475–477. En este archivo se compila la parte de `stb_image.h` que lee JPEG. 479–482. Se pasa una ruta y se reciben el ancho, el alto y los canales originales. `STBI_rgb_alpha` pide cuatro bytes por píxel en la imagen devuelta. El JPEG no tiene transparencia y se añade alfa opaco.
- 483–486. Si falla la lectura, se muestra la ruta y se devuelve cero. Así la escena conserva el color de ese modelo y puede seguir dibujando los demás.

### Crear la textura y copiar los píxeles a OpenGL

[Objects.cpp · líneas 488–498](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L488-L498)

```cpp
    GLuint id;
    glGenTextures(1, &id);
    glBindTexture(GL_TEXTURE_2D, id);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, ancho, alto, 0, GL_RGBA, GL_UNSIGNED_BYTE, imagen);
    glGenerateMipmap(GL_TEXTURE_2D);
    stbi_image_free(imagen);
    return id;
}
```

- 488–490. `glGenTextures` reserva un identificador y `glBindTexture` selecciona el objeto que recibirán las llamadas siguientes. 491–492. `GL_REPEAT` repite el patrón en ambas direcciones. Por ejemplo, U = 2,25 toma el mismo punto que U = 0,25.
- 493–495. Se elige el filtro trilineal, se sube el nivel 0 en RGBA y se generan versiones reducidas, llamadas mipmaps. Para una zona lejana la GPU filtra entre dos tamaños próximos. Así se reduce el parpadeo de las hojas pequeñas.
- 496–497. Tras la copia se libera la memoria de la CPU con `stbi_image_free` y se devuelve el identificador de OpenGL. Liberar los píxeles temporales conserva la textura de la GPU.

### Localizar el atributo y el interruptor

[Objects.cpp · líneas 540–541](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L540-L541)

```cpp
aUVLocation=shaderProgram->attrib("a_UV");
uUsarTexturaLocation=shaderProgram->uniform("u_UsarTextura");
```

- `a_UV` cambia en cada vértice. `u_UsarTextura` conserva su valor durante el dibujo del objeto. Sus ubicaciones se consultan en `InitGL` una vez enlazado el programa.

### Cargar los cuatro mapas una sola vez

[Objects.cpp · líneas 567–578](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L567-L578)

```cpp
// Cada imagen se carga una vez y se comparte entre las copias del modelo.
// El cristal queda en la unidad 1. La unidad 0 cambia con cada objeto.
glActiveTexture(GL_TEXTURE1);
glUniform1i(shaderProgram->uniform("u_Cristal"), 1);
const GLuint cristal = CargarTextura("../../Texturas/modular_factory_facade_windows_diff_1k.jpg");
glUniform1i(shaderProgram->uniform("u_HayCristal"), cristal != 0);
glActiveTexture(GL_TEXTURE0);
glUniform1i(shaderProgram->uniform("u_Textura"), 0);
texturaParque = CargarTextura("../../Texturas/brown_mud_leaves_01_diff_1k.jpg");
texturaFachada = CargarTextura("../../Texturas/white_stucco_02_diff_1k.jpg");
texturaAsfalto = CargarTextura("../../Texturas/asphalt_track_diff_1k.jpg");
glBindTexture(GL_TEXTURE_2D, 0);
```

- 568–572. Se selecciona la unidad 1. El sampler `u_Cristal` recibe el índice 1. `CargarTextura` deja el mapa del cristal enlazado a esa unidad. Si el JPEG falla, su identificador vale cero y `u_HayCristal` queda desactivado.
- 573–574. Se activa la unidad de textura 0. Al `sampler2D` se le entrega el índice de esa unidad. El identificador de la imagen se utilizará en `glBindTexture`.
- 575–578. Las rutas parten de `bin/Debug` o `bin/Release`. Los ocho edificios comparten `texturaFachada` y las cuatro copias de la carretera comparten `texturaAsfalto`. Se suelta el enlace de la unidad 0. El de la unidad 1 sigue activo.

### Elegir la imagen de cada objeto

[Objects.cpp · líneas 360–365](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L360-L365)

```cpp
GLuint textura = 0;
if (escena.texturas) {
    if (tipo == PARQUE_ID) textura = escena.texturaParque;
    if (tipo == PISO_ID)   textura = escena.texturaFachada;
    if (tipo == CALLES_ID) textura = escena.texturaAsfalto;
}
```

- La casilla de la línea 962 modifica `escena.texturas`, que empieza a 1 en la línea 435. Si se desactiva, el identificador local sigue a cero. Con la casilla activa, solo el parque, los edificios y la carretera reciben una imagen.

### Indicar dónde se encuentran las UV y dibujar

[Objects.cpp · líneas 366–374](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L366-L374)

```cpp
if (textura) {
    glBindTexture(GL_TEXTURE_2D, textura);
    glUniform1i(escena.uUsarTexturaLocation, 1);
    glEnableVertexAttribArray(escena.aUVLocation);
    // En el VBO, las UV siguen a los seis floats de posición y normal.
    glVertexAttribPointer(escena.aUVLocation, UV_COMPONENT_COUNT, GL_FLOAT, false, STRIDE,
                          reinterpret_cast<const void*>(6 * sizeof(float)));
}
glDrawArrays(GL_TRIANGLES, 0, num_vertices0);
```

- 366–369. Si hay una imagen válida, se enlaza, se activa el uso del mapa en el shader y se habilita el atributo de UV. El VBO de la malla ya está enlazado desde la línea 355.
- 370–374. OpenGL lee dos floats a partir del byte 24 y avanza `STRIDE` bytes por vértice. Las UV del segundo comienzan en 32 + 24 = 56. `glDrawArrays` consume esos atributos al formar los triángulos.

### Dejar preparado el siguiente objeto

[Objects.cpp · líneas 375–380](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L375-L380)

```cpp
if (textura) {
    glDisableVertexAttribArray(escena.aUVLocation);
    glUniform1i(escena.uUsarTexturaLocation, 0);
    glBindTexture(GL_TEXTURE_2D, 0);
}
glBindBuffer(GL_ARRAY_BUFFER, 0);
```

- Se deshabilita el atributo UV, se apaga el interruptor del shader y se desenlaza la imagen de la unidad 0. Se suelta el VBO. Este paso permite que el coche use sus propios punteros de vértices sin heredar las UV ni la textura de la calle.

### Enviar las UV al fragmento

[Shaders/VertexShader.glsl · líneas 19–24](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Shaders/VertexShader.glsl#L19-L24)

```glsl
void main()
{
    v_UV = a_UV;
    v_Vista = u_MVMatrix * a_Position;
    v_Normal = mat3(u_MVMatrix) * a_Normal;
    gl_Position = u_ProjectionMatrix * v_Vista;
```

- `a_UV` se declara como `in vec2` en la línea 5 y `v_UV` como `out vec2` en la 13. La línea 21 copia la pareja. Al rasterizar, OpenGL interpola las UV entre los vértices. La proyección de la cámara afecta a la posición del vértice y la imagen permanece fija sobre el objeto.

### Relacionar las unidades de textura con las UV

[Shaders/FragmentShader.glsl · líneas 4–10](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Shaders/FragmentShader.glsl#L4-L10)

```glsl
uniform vec4 u_Color;
uniform bool u_UsarTextura;
uniform sampler2D u_Textura, u_Cristal;
uniform bool u_HayCristal;
in vec4 v_Vista;
in vec3 v_Normal;
in vec2 v_UV;
```

- `u_Color` es el color original. `u_UsarTextura` controla el objeto que se está dibujando. `u_Textura` y `u_Cristal` permiten consultar la unidad 0 y la 1 con el mismo par de coordenadas `v_UV`.

### Elegir la imagen y combinarla con la iluminación

[Shaders/FragmentShader.glsl · líneas 34–45](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Shaders/FragmentShader.glsl#L34-L45)

```glsl
// U positiva o cero usa el mapa principal. Entre -1 y 0 se reserva para el cristal.
vec3 base = u_Color.rgb;
if (u_UsarTextura && v_UV.x >= 0.0)
    base = texture(u_Textura, v_UV).rgb;
else if (u_UsarTextura && u_HayCristal && v_UV.x > -1.0) {
    // El cristal toma un tono azulado al reflejar la parte alta del cielo.
    vec3 N = normalize(mat3(u_InvVista) * v_Normal);
    vec3 R = reflect(-direccionObservador(v_Vista), N);
    float cielo = smoothstep(-0.12, 0.24, R.y);
    base = texture(u_Cristal, v_UV).rgb * vec3(0.72, 1.0, 1.15) + cielo * vec3(0.13, 0.26, 0.36);
}
color = vec4(base * luz.x + vec3(luz.y), u_Color.a);
```

- 35–38. Se parte del color original. Con la opción activada, U ≥ 0 consulta el mapa principal. Si la primera condición falla y U > −1, se consulta el cristal siempre que se haya cargado. U = −0,75 busca el mismo punto que U = 0,25 gracias a `GL_REPEAT`.
- 40–42. `N` es la normal en el mundo. `reflect` refleja el rayo que llega de la cámara. Si la dirección reflejada apunta hacia arriba, su componente Y es positiva. `smoothstep` suaviza el cambio de tono al subir o bajar la vista.
- 43. Se conserva el detalle del JPEG y se le da un tono azulado según la dirección reflejada. El efecto simula el cielo sobre vidrio opaco. La escena se dibuja una sola vez y los objetos cercanos no aparecen reflejados.
- 45. `luz.x` multiplica la base por el factor ambiental y difuso. `luz.y` se suma por igual a los tres canales para obtener un brillo blanco. El alfa procede del modelo. Así, incluso con iluminación plana, las hojas conservan su detalle.

> **Prueba práctica**<br>
> Alterna «Propiedades → Texturas» bajo un arco y mira las ventanas de las esquinas desde la calle. Eleva la cámara para comprobar el cambio de tono. Los marcos permanecen iguales.

**Pregunta de examen**<br>
¿Cómo puede una sola malla mostrar estuco, vidrio y el color original sin dividirla en tres dibujos?

<details>
<summary>Ver respuesta razonada</summary>

Las UV identifican la superficie en cada triángulo. El fragmento elige entre dos samplers y el color del modelo. Los identificadores de las texturas se enlazan a unidades de OpenGL y los samplers reciben los índices de esas unidades.

</details>

[Volver al índice](#indice)

<a id="tema-16"></a>

## 1.16 · Sombreado plano, Gouraud y Phong

Los tres métodos comparten la función de iluminación. Lo que cambia es dónde se evalúa y qué información interpola OpenGL entre los vértices.

### Relacionar la lista con el enumerado

[Objects.cpp · líneas 954–957](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L954-L957)

```cpp
GLUI_Listbox *sombreado = new GLUI_Listbox(obj_panel, "Sombreado", &escena.sombreado);
sombreado->add_item(GOURAUD, "Gouraud");
sombreado->add_item(PLANO, "Plano");
sombreado->add_item(PHONG, "Phong");
```

- `Objects.h`, línea 55, asigna 0 a Gouraud, 1 a Plano y 2 a Phong. La lista guarda el número en `escena.sombreado`. Se envía en 769. En 630 se decide si un coche concreto lleva el estilo especial.

### Elegir qué puede interpolarse

[Shaders/VertexShader.glsl · líneas 11–15](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Shaders/VertexShader.glsl#L11-L15)

```glsl
out vec4 v_Vista;
out vec3 v_Normal;
out vec2 v_UV;
out vec2 v_Gouraud;
flat out vec2 v_Plano;
```

- Posición, normal, UV e iluminación Gouraud pasan al fragmento como salidas interpolables. La palabra `flat` en `v_Plano` hace que todo el triángulo reciba el valor de un vértice de referencia. El fragment shader repite el modificador en la línea 12.

### Iluminar por vértice cuando corresponde

[Shaders/VertexShader.glsl · líneas 30–33](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Shaders/VertexShader.glsl#L30-L33)

```glsl
} else if (u_Sombreado < 2) {
    v_Gouraud = iluminar(v_Vista, v_Normal);
    v_Plano = v_Gouraud;
}
```

- Si el modo es 0 o 1, se calcula `iluminar` en cada vértice y el resultado se copia a dos salidas. En la primera se interpolan los dos factores de iluminación. La segunda conserva un valor constante. El modo plano de esta práctica usa ese vértice de referencia y no recalcula la normal geométrica de la cara.

### Seleccionar la iluminación de cada fragmento

[Shaders/FragmentShader.glsl · líneas 21–32](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Shaders/FragmentShader.glsl#L21-L32)

```glsl
if (u_Sombreado == 4) {
    color = vec4(0.0, 0.0, 0.0, 1.0);
    return;
}

vec2 luz;
if (u_Sombreado == 1)
    luz = v_Plano; // La iluminación es constante por triángulo.
else if (u_Sombreado == 2 || u_Sombreado == 3)
    luz = iluminar(v_Vista, v_Normal);
else
    luz = v_Gouraud;
```

- 21–24. El contorno especial pinta negro y termina. 26–28. Plano usa el valor constante. 29–30. Phong evalúa la luz usando la posición y la normal interpoladas. El modo CEL también sigue esta ruta y cuantiza el resultado. 31–32. Gouraud recibe la iluminación interpolada. La línea 45 combina la luz con el color del modelo o de la textura.

### Normalizar de nuevo en Phong

[Shaders/Iluminacion.glsl · líneas 28–29](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Shaders/Iluminacion.glsl#L28-L29)

```glsl
vec3 P = (u_InvVista * vista).xyz;
vec3 N = normalize(mat3(u_InvVista) * normal);
```

- Interpolar dos vectores unitarios puede producir un vector más corto. Su longitud alteraría el producto escalar y el brillo. Se normaliza antes de iluminar. El modelo de reflexión especular del 1.11 y el sombreado Phong son conceptos distintos.

> **Prueba práctica**<br>
> Desactiva «Estilo comic». En sólido y seguimiento, compara los tres modos sobre el asfalto y una superficie curva. Mueve una luz para resaltar los brillos.

**Pregunta de examen**<br>
Un brillo cae en mitad de un triángulo grande, lejos de sus vértices. ¿Qué método lo detectará mejor?

<details>
<summary>Ver respuesta razonada</summary>

Phong, porque evalúa la luz en los fragmentos interiores. Gouraud solo interpola valores de luz calculados en las esquinas. Si ninguna recoge el brillo, la interpolación no puede recuperarlo.

</details>

[Volver al índice](#indice)

<a id="tema-17"></a>

## 1.17 · Ampliación propuesta · estilo de cómic

El contorno identifica la selección obligatoria del 1.4. Las cuatro bandas de luz son una ampliación visual opcional. Su valoración académica depende del profesor.

### Controlar el efecto

[Objects.cpp · línea 961](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L961)

```cpp
new GLUI_Checkbox(obj_panel, "Estilo comic", &escena.estiloComic);
```

- La casilla se vincula a `estiloComic`, inicializado a 1 en 434. Apagarla permite estudiar los materiales y los tres modos generales sobre el coche seleccionado sin perder el marcador.

### Limitarlo a un coche

[Objects.cpp · líneas 628–631](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L628-L631)

```cpp
const int id = cars[i]->ID;
glStencilFunc(GL_ALWAYS, id, 0xFF);
glUniform1i(uSombreadoLocation, id == seleccion && estiloComic ? CEL : sombreado);
cars[i]->Render(seleccion, reflejo);
```

- El ID de cada coche se compara con el seleccionado. Solo si coincide y la casilla está activa se envía CEL, valor 3. La carrocería y las cuatro ruedas se dibujan bajo la misma elección. Los demás objetos conservan el sombreado elegido en el panel.

### Convertir la luz continua en cuatro bandas

[Shaders/Iluminacion.glsl · líneas 48–53](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Shaders/Iluminacion.glsl#L48-L53)

```glsl
if (u_Sombreado == 3) {
    // Cuatro bandas de luz directa conservando el color de la carrocería.
    float nivel = floor(min(difusaTotal + brillo, 1.0) * 3.0 + 0.5) / 3.0;
    return vec2(u_Ambiente + nivel, 0.0);
}
return vec2(u_Ambiente + difusaTotal, brillo);
```

- 50. Primero se suman las contribuciones directas y se limita el máximo a 1. Multiplicar por 3 lleva el intervalo a [0, 3]. Sumar 0,5 y aplicar `floor` redondea al entero más cercano. Dividir entre 3 da 0, 1/3, 2/3 o 1.
- 51. Se suma el ambiente a la banda y se pone a cero la segunda componente. El fragmento multiplica ese nivel por el color base de la carrocería. 53. Fuera del modo CEL se conserva la respuesta continua con el brillo blanco separado.
- Con luz directa 0,60, el cálculo da `floor(0,60 × 3 + 0,5) / 3 = 2/3`. Para N niveles utilizarías N − 1 en lugar de 3, con N mayor que 1.

### Expresar dos píxeles en pantalla

[Objects.cpp · líneas 1142–1145](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Objects.cpp#L1142-L1145)

```cpp
glViewport(x, y, ancho, alto);
// Dos píxeles en coordenadas normalizadas del viewport.
glUniform2f(escena.uBordeLocation, 4.0f / ancho, 4.0f / alto);
escena.xy_aspect = static_cast<float>(ancho) / alto;
```

- El intervalo normalizado va de −1 a 1 y mide dos unidades. Dos píxeles equivalen a 4 dividido por la dimensión correspondiente. Se actualizan X e Y al redimensionar para que el grosor objetivo se mantenga.

### Expandir la segunda pasada

[Shaders/VertexShader.glsl · líneas 26–29](https://github.com/oscuro088/GC/blob/68e2f5f30384d13980e6936dae39c74836c5a050/Shaders/VertexShader.glsl#L26-L29)

```glsl
if (u_Sombreado == 4) {
    // Desplazar la silueta hacia fuera sin variar su profundidad.
    vec2 n = (u_ProjectionMatrix * vec4(v_Normal, 0.0)).xy;
    gl_Position.xy += u_Borde * gl_Position.w * n / max(length(n), 0.00001);
```

- La pasada CONTORNO, valor 4, proyecta la normal como dirección con W igual a cero. Divide por la longitud con un mínimo que evita dividir por cero. Desplaza las componentes X e Y del vértice. Multiplicar por la W de la posición compensa la posterior división de perspectiva.
- El stencil del 1.4 deja ver solo la parte expandida que cae fuera de los coches, y `FragmentShader.glsl`, 21–23, la pinta negra. El ancho puede variar en aristas con normales discontinuas o casi paralelas a la mirada.

> **Prueba práctica**<br>
> En seguimiento, activa y desactiva «Estilo comic». Selecciona después el otro vehículo y pulsa el fondo. El anterior recupera el sombreado general y desaparece el marcador al deseleccionar.

**Pregunta de examen**<br>
¿Por qué se cuantiza la luz después de sumar las tres fuentes?

<details>
<summary>Ver respuesta razonada</summary>

Si se redondeara cada luz por separado, la suma tendría más de cuatro niveles posibles. Al cuantizar una sola vez se obtienen cuatro bandas de luz directa para cada color base.

</details>

[Volver al índice](#indice)
