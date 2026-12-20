# CarGL · Checklist de la práctica 2

**15 de 16 apartados obligatorios completos.** Las casillas se marcan cuando se pueden demostrar todos los requisitos del apartado. «Parcial» indica qué funciona y qué falta. La numeración sigue el [enunciado de la práctica](GC___Práctica_2__Programación_con_OpenGL__CarGL.pdf).

## Escena, vehículos y cámaras

- [x] **1.1 · Carga y posicionamiento de modelos.** La ciudad usa ocho modelos 3DS con instancias, posiciones, giros y escalas. Se puede comprobar la distribución de las nueve manzanas en planta.
- [ ] **1.2 · Vehículo propio, desplazamiento y giro.** Parcial. El Ford permite conducir y girar a la vez. Las ruedas delanteras se orientan según la curva y cada rueda gira según su recorrido. Cada carrocería admite un color RGB independiente. Solo falta sustituir el Ford de ejemplo por un modelo propio para cumplir el PDF.
- [x] **1.3 · Cámaras.** Libre, aérea y de seguimiento. Las dos últimas siguen al coche seleccionado. La vista cenital usa un vector vertical de pantalla perpendicular a la mirada.
- [x] **1.4 · Selección 3D.** En planta, pulsa la carrocería o las ruedas de cada coche y comprueba el panel «Seleccion». El stencil guarda el ID visible. El coche elegido tiene un contorno negro. Al pulsar el fondo se deselecciona y la cámara vuelve a libre. Arrastrar la vista conserva la selección.
- [x] **1.5 · Proyecciones y vistas.** Doce vistas globales, ángulo y reducción editables en la oblicua general y cubo de referencia XYZ. La orientación y la proyección se aplican sin cambiar los modelos.
- [x] **1.6 · Control con el ratón.** La cámara libre gira sobre sí misma. El zoom conserva el centro del encuadre tras girar o desplazar la vista. Ctrl limita los gestos originales al eje Z. El botón central permite orbitar y, con Mayús, desplazar el punto de mira.

## Visibilidad

- [x] **1.7 · Descarte de caras posteriores.** En «Propiedades», activa «Culling» para descartar las caras posteriores. El efecto se aprecia bien en modo alámbrico.
- [x] **1.8 · Caras frontales.** Con «Culling» activo, alterna «Frontal» entre antihorario (CCW) y horario (CW) para invertir las caras visibles.
- [x] **1.9 · Modos de visualización.** En «Modo», elige sólido, alámbrico o puntos. Usa la cámara de seguimiento para comparar el detalle del coche.
- [x] **1.10 · Prueba de profundidad.** Alterna «Z Buffer» en cualquiera de los tres modos. Al desactivarlo, el orden de dibujo determina qué superficies se ven.

## Iluminación, materiales y texturas

- [x] **1.11 · Iluminación especular.** El brillo depende de la normal, la dirección de la luz y la del observador. Desactiva «Estilo comic», elige «COCHE 1» y «Seguimiento». Avanza con ↑ mientras giras con ← o → y observa cómo cambia el reflejo en la caja del vehículo.
- [x] **1.12 · Iluminación ambiental.** En «Luces», apaga las tres luces puntuales y varía «Ambiente» entre 0 y 1 para aislar su efecto. El valor inicial es 0,15.
- [x] **1.13 · Fuentes de luz.** Despliega «Luz 1», «Luz 2» o «Luz 3». Cada luz tiene encendido, intensidad de 0 a 1 y coordenadas X, Y, Z de −100 a 100. Prueba a moverlas de una en una con la vista en planta.
- [x] **1.14 · Materiales.** La pintura, el caucho, el metal y las superficies mates tienen distinta reflexión difusa, intensidad especular y concentración del brillo. Con «Estilo comic» desactivado, elige Phong y mueve una luz sobre el coche y compara la carrocería, las ruedas, las farolas y el suelo.
- [x] **1.15 · Texturas de color.** Acércate a la fuente y alterna «Propiedades → Texturas». Comprueba la tierra con hojas del parque, el asfalto y el estuco continuo sobre los arcos de los soportales. Mira las ventanas de las esquinas desde distintas alturas para comprobar cómo cambia el reflejo azulado. Los marcos y las aceras mantienen su color. Las UV se definieron en Blender y se exportaron en los tres modelos 3DS.
- [x] **1.16 · Sombreado.** Desactiva «Estilo comic». En «Propiedades → Sombreado», alterna entre Plano, Gouraud y Phong con el modo sólido y la cámara de seguimiento. Observa el asfalto bajo el coche naranja. Plano mantiene una iluminación por triángulo, Gouraud interpola los factores de iluminación de los vértices y Phong calcula la luz en cada fragmento con la normal interpolada y normalizada.

## Ampliaciones opcionales

- [x] **1.17 · Ampliación propuesta.** «Propiedades → Estilo comic» aplica cuatro bandas de luz al coche seleccionado y a sus ruedas. Al desactivarlo, el contorno del 1.4 sigue visible y se recupera el sombreado general. Su valoración como ampliación corresponde al profesor.

## Cómo demostrar la conducción

1. Elige «COCHE 1» y «Seguimiento». Con el puntero sobre la escena, avanza con ↑ hasta el cruce. Sin soltar ↑, mantén ← o →. La dirección vuelve al centro cuando sueltas la flecha lateral.
2. Mantén la flecha lateral, suelta ↑ y pulsa ↓. El coche se detiene y recorre la curva en sentido inverso.
3. En «Aerea», desmarca «Opciones → Dibujar Coche» y deja «Dibujar Ruedas» activo. Pulsa solo ← o → para comprobar que la rueda delantera interior se orienta más que la exterior y la carrocería permanece en su sitio. Vuelve a activar «Dibujar Coche».
4. Despliega «Color coche 1» o «Color coche 2» en «Seleccion». Cambia los canales rojo, verde y azul entre 0 y 1 y comprueba que las ruedas y el otro coche conservan su color.

## Cómo demostrar las cámaras y las vistas

1. En «Seleccion», elige «COCHE 1» o «COCHE 2». En «Camara y proyeccion», alterna entre «Aerea» y «Seguimiento». Usa ↑ y ↓ para avanzar y retroceder, y ← y → para girar. Cambia de coche mientras lo sigues.
2. Elige «NINGUNO» para volver a la cámara libre. Si activas una cámara de vehículo sin selección, se selecciona el primer coche.
3. En «Vista libre», recorre las doce vistas. Elegir una vista activa la cámara libre y elimina los ajustes manuales anteriores. «Resetear Posicion» recupera la orientación de la vista elegida.
4. Activa «Cubo de referencia XYZ». Las aristas rojas siguen X, las verdes Y y las azules Z. Compara los grupos de aristas que convergen en las perspectivas frontal, angular horizontal y angular elevada.
5. Compara planta, alzado y perfil. Luego compara las longitudes proyectadas de las aristas en isométrica, dimétrica y trimétrica. En la primera coinciden las tres, en la segunda coinciden dos y en la tercera las tres son distintas.
6. Compara caballera y Cabinet. Ambas usan 45° y la profundidad se representa a escala 1 y 0,5, respectivamente. En «Oblicua general», cambia «Angulo (grados)» y «Reduccion» para comprobar los dos efectos.
7. Elige «Angular elevada» y activa «Permitir Movimiento». Arrastra suavemente hacia la derecha con el botón izquierdo. La cámara mira a la derecha y el parque se desplaza a la izquierda. Desplázate con Mayús y el botón izquierdo, y vuelve a girar desde la nueva posición. Con los botones izquierdo y derecho, mantén Ctrl al iniciar un gesto para actuar sobre Z.
8. Centra un banco o una esquina de un edificio lejos de la fuente. Arrastra hacia arriba y hacia abajo con el botón derecho. El detalle elegido debe permanecer en el centro de la imagen al acercar y alejar el zoom. Para avanzar o retroceder en perspectiva, usa Mayús + Ctrl y arrastra con el botón izquierdo.
9. En «Libre», restablece la vista y arrastra con el botón central para orbitar. Usa Mayús y el central para desplazar el punto de mira y vuelve a orbitar. Gira la rueda o arrastra con Ctrl y el botón central para hacer zoom. Comprueba que se conserva la selección del coche.

## Entrega y revisión

- [ ] Compilar en Windows con Code::Blocks y comprobar que el ejecutable entregado corresponde al código final y encuentra los modelos, shaders y texturas.
- [ ] Preparar el informe breve en PDF y entregar en Moodle el código, el ejecutable y el informe.
- [ ] Demostrar y explicar los apartados en la revisión presencial. El enunciado fija la entrega en la semana del 14 al 18 de diciembre.
