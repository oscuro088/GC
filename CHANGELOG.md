# Historial de cambios de CarGL

Este archivo recoge los cambios realizados con Codex. Añade cada cambio al historial en el mismo commit que lo incorpora, con la fecha y un resumen breve.

## 2026-12-20

### Guía de estudio de los soportales y las ventanas

- El apartado 1.15 explica cómo proyectar el estuco sobre los arcos, seleccionar dos texturas en un mismo modelo y calcular el tono del cristal. Se actualizaron los ejemplos, los enlaces y los números de línea del PDF y de la guía en Markdown.

### Soportales y cristales de los edificios (apartado 1.15)

- Se corrigieron las UV de `piso.3ds`. El estuco cubre los 32 soportes de cada edificio, incluidas las superficies curvas y la cara inferior de los voladizos de la planta baja.
- Las ventanas y los accesos acristalados usan el mapa de ventanas de [Modular Factory Facade](https://polyhaven.com/a/modular_factory_facade), de Poly Haven. Un reflejo azulado varía con el punto de vista. Los marcos, la acera y la cubierta conservan su color.
- La casilla «Texturas» controla los cuatro mapas. Se actualizaron la guía rápida, la checklist y las instrucciones para exportar las UV.

### Guía de estudio de texturas

- Se explica el recorrido desde las UV exportadas por Blender hasta el color del fragmento. El apartado 1.15 incluye ejemplos de carga, filtrado, repetición y aplicación del mapa a cada superficie.
- Se actualizaron los ejemplos de iluminación y sombreado, los números de línea y los enlaces a la versión del código que incluye las texturas.

### Texturas del parque, las fachadas y la carretera (apartado 1.15)

- Se ajustaron en Blender las coordenadas UV de `parque.3ds`, `piso.3ds` y `carretera.3ds`. Las ventanas, la cubierta y la acera conservan el color original. Se mantienen las posiciones y el orden de los triángulos.
- Se incorporaron los tres mapas de color de Poly Haven a 1K. La escena los carga una sola vez y los combina con la iluminación de Plano, Gouraud y Phong. La casilla «Propiedades → Texturas» permite comparar el resultado con los colores originales.
- Se actualizaron la checklist y la guía rápida. En [Texturas](Texturas/README.md) se indican el origen y la asignación de los mapas.

## 2026-12-19

### Guía de estudio de la órbita

- El apartado 1.6 explica los gestos del botón central, la lectura de la rueda en Windows y el cálculo que mantiene centrado el punto de mira. Se actualizaron los enlaces y los números de línea de la guía y del PDF.

### Navegación con el botón central (apartado 1.6)

- En cámara libre, arrastra con el botón central para orbitar alrededor del punto de mira, con Mayús para desplazarlo o con Ctrl para hacer zoom. Cada paso de la rueda multiplica o divide el zoom por 1,2.
- El botón izquierdo conserva el giro desde la propia cámara y el clic de selección. Siguen disponibles el botón derecho y los controles originales sobre Z.
- El código cambia únicamente en `Objects.cpp`. La ventana de Windows recibe la rueda sin sustituir el GLUT de la práctica. Se actualizaron la guía rápida y la checklist.

## 2026-12-18

### Guía de estudio del zoom

- Se actualizó la explicación de los apartados 1.3, 1.5 y 1.6 en la guía y el PDF. Incluye una comprobación del centro de la imagen y la diferencia entre ampliar el encuadre y avanzar por la escena.

### Zoom de la cámara libre (apartados 1.3 y 1.6)

- El botón derecho y el control inferior «Zoom» amplían la imagen alrededor del centro del encuadre actual. La escala se aplica a X e Y después de la proyección. La posición y la orientación de la cámara se conservan.
- En perspectiva se puede avanzar y retroceder en la dirección de la mirada con Mayús + Ctrl y el botón izquierdo. Se actualizaron la checklist y la guía rápida.

### Guía de estudio actualizada para la cámara libre

- Los apartados 1.3 y 1.6 explican el orden del giro y la traslación, la sensibilidad y el uso de la matriz traspuesta al arrastrar. La guía y el PDF enlazan al código de `3a84bcc`.

### Giro de la cámara libre (apartados 1.3 y 1.6)

- La vista libre gira sobre la posición actual del observador, incluso después de desplazarse. El control inferior «Rotacion camara» usa el mismo punto de giro.
- El botón izquierdo gira 0,08° por píxel en perspectiva. Las vistas paralelas y el giro sobre Z mantienen 0,35° por píxel. Mayús y el botón izquierdo desplazan según los ejes de la pantalla.
- Se actualizaron la checklist y la guía rápida. Se comprobó el punto de giro en las doce vistas, la vuelta desde las cámaras del vehículo y la selección por clic.

### Guía de estudio para el examen

- Se añadieron [la guía de estudio](GUIA_ESTUDIO.md) y [su versión imprimible](GUIA_ESTUDIO.pdf), separadas de la memoria. Reúnen fragmentos del código de `b7de015`, explicaciones, pruebas y preguntas razonadas de los apartados 1.1 a 1.17.
- Se actualizaron los números de línea de [la guía rápida](GUIA_CODIGO.txt).

### Selección por clic y estilo de cómic (apartados 1.4 y 1.17)

- La carrocería y sus ruedas comparten un ID de stencil. Un clic selecciona el vehículo visible y actualiza el panel. El fondo devuelve la cámara al modo libre. Arrastrar sigue moviendo la vista.
- El seleccionado tiene un contorno negro. La casilla «Propiedades → Estilo comic» permite alternar entre cuatro bandas de luz y el sombreado general sin quitar el marcador.
- La ventana solicita una muestra por píxel para leer el stencil de forma consistente. Esto puede dejar bordes más dentados. Se conservan el doble búfer y la prueba de profundidad.
- Usa **Build → Rebuild** tras actualizar los archivos C++ y GLSL.

### Materiales (apartado 1.14)

- Se asignaron pintura a la carrocería, caucho a las ruedas, metal a farolas y papeleras y un acabado mate al resto de la ciudad. Cada material regula la reflexión difusa, la especular y la concentración del brillo.
- El shader compartido aplica los materiales en Plano, Gouraud y Phong. Tras actualizar, usa **Build → Rebuild** para que el ejecutable envíe los nuevos parámetros.

### Compatibilidad de la conducción con MinGW (apartado 1.2)

- Se sustituyó `std::hypot` por el cálculo equivalente con `std::sqrt`. La inicialización de las ruedas y los controles de teclado ahora son compatibles con C++98.
- `Load3DS` acepta rutas de solo lectura para evitar avisos al cargar los modelos. Se actualizaron las líneas de `main.cpp` en la guía.
- Para aplicar la corrección, usa **Build → Rebuild** en Code::Blocks. Puedes mantener la configuración actual del compilador.

## 2026-12-14

### Conducción del Ford (apartado 1.2)

- Las flechas de marcha y dirección se pueden mantener pulsadas a la vez. El eje trasero sigue un arco y el coche conserva su orientación en parado.
- La dirección de Ackermann orienta las ruedas delanteras con ángulos distintos. Las cuatro ruedan según la distancia que recorre cada una, también al retroceder.
- En «Seleccion» se puede personalizar el color RGB de cada carrocería. Se conserva el Ford existente y queda pendiente el modelo propio del enunciado.
- Se actualizaron la checklist y las líneas de `GUIA_CODIGO.txt`. Tras descargar los cambios, selecciona Release y usa **Build → Rebuild** en Code::Blocks para regenerar el ejecutable.

### Guía del código

- Se añadió `GUIA_CODIGO.txt` con los archivos, líneas y funciones de los apartados 1.1 a 1.17. Las referencias corresponden al código de `a557d0f` e indican qué queda pendiente.

### Sombreado (apartado 1.16)

- Se añadió «Propiedades → Sombreado» con los modos Plano, Gouraud y Phong. Gouraud conserva el aspecto inicial de la escena.
- Los tres modos comparten el cálculo de las luces en `Shaders/Iluminacion.glsl`. Plano usa `flat` para aplicar el color de un único vértice a todo el triángulo.
- Los shaders requieren GLSL 1.30 (OpenGL 3.0). Tras actualizar, usa **Build → Rebuild** en Code::Blocks para que el ejecutable cargue también el archivo compartido.

### Iluminación (apartados 1.11 a 1.13)

- Se añadió el brillo especular por vértice. La atenuación usa la distancia en la escena para que el zoom no cambie la intensidad de las luces.
- En «Luces» se puede regular «Ambiente» y ajustar el encendido, la intensidad y la posición XYZ de tres luces puntuales independientes.
- El programa y el shader de vértices intercambian datos nuevos. Tras actualizar el proyecto, usa **Build → Rebuild** en Code::Blocks antes de ejecutarlo.

### Visibilidad (apartados 1.7 a 1.10)

- En «Propiedades», «Culling» activa el descarte de caras posteriores y «Frontal» permite elegir entre CCW y CW.
- «Modo» permite dibujar en sólido, alámbrico o puntos. «Z Buffer» funciona de forma independiente en los tres modos.
- Se mantiene la configuración inicial en sólido, con frente antihorario, descarte desactivado y profundidad activada.

### Cámaras y proyecciones (apartados 1.3 y 1.5)

- Se añadieron las cámaras libre, aérea y de seguimiento en el panel «Camara y proyeccion». Las dos últimas toman como referencia el coche seleccionado.
- Las flechas izquierda y derecha giran el coche para probar el seguimiento. Las flechas arriba y abajo lo desplazan según su orientación. La carrocería y las ruedas comparten el giro.
- «Vista libre» permite elegir las doce vistas del enunciado. Se añadieron los ajustes de la oblicua general y un cubo de referencia con aristas de colores para cada eje global.
- Se adaptó el desplazamiento del ratón a las proyecciones ortográficas. Si el área de dibujo queda sin ancho o alto, se conserva la última proporción válida para evitar el fallo de GLM.
- Se limitó la declaración de precisión del shader de fragmentos a OpenGL ES para que también compile en OpenGL de escritorio con Mesa.
- Se añadió la [checklist de la práctica](CHECKLIST.md) con los requisitos pendientes y una guía de comprobación.

## 2026-11-30

### Control de la cámara con el ratón (apartado 1.6)

- En la vista 3D, arrastra con el botón izquierdo para girar. Mantén Ctrl al iniciar el arrastre para girar en el eje Z.
- Arrastra con Mayús y el botón izquierdo para desplazar la vista en X e Y. Añade Ctrl para desplazarla en Z.
- Arrastra verticalmente con el botón derecho para cambiar el zoom. Mantén Ctrl al iniciar el arrastre para escalar solo la profundidad de la vista.
- Los controles del panel siguen sincronizados. «Resetear Posicion» recupera el encuadre inicial y restablece ambos escalados.

### Escena de la ciudad

- Se creó un parque con la fuente en el centro y ocho manzanas de edificios conectadas por calles.
- Se colocaron 8 palmeras, 8 bancos, 12 farolas y 2 papeleras en cada manzana, incluido el parque.
- Se corrigieron los orígenes de los modelos y la escala de la farola para reproducir la distribución de la exportación 3DS de referencia.
- Las instancias de cada modelo comparten un búfer de OpenGL. Se ajustó la vista inicial para mostrar toda la ciudad y se situaron los dos coches sobre una calle.

[Commit `7a42f21`](https://github.com/oscuro088/GC/commit/7a42f213e49a4383708c22a25d1c84dbc3940763)

## 2026-11-24

- Se incorporó `piso.3ds` a la escena. [`d1128d6`](https://github.com/oscuro088/GC/commit/d1128d6efe4cfe6ab5850f93db71df21c2118ef6)
- Se centró el piso en los ejes X y Z. [`d26efa9`](https://github.com/oscuro088/GC/commit/d26efa952feacc451d5936d1c24a7a981210ef24)
- Se alineó la base del piso con el suelo de la escena en `Y = 0`. [`9641e32`](https://github.com/oscuro088/GC/commit/9641e3224e9b5e8650687c38ed0e928396b1e680)
