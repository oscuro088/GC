# Mapas de color de CarGL

Los cuatro JPEG de 1024 × 1024 píxeles proceden de [Poly Haven](https://polyhaven.com/license) y tienen licencia CC0. El apartado 1.15 utiliza el mapa de color difuso de cada material.

| Superficie | Modelo | Mapa de color | Fuente |
| --- | --- | --- | --- |
| Suelo del parque | `parque.3ds` | `brown_mud_leaves_01_diff_1k.jpg` | [Brown Mud Leaves 01](https://polyhaven.com/a/brown_mud_leaves_01) |
| Fachadas y soportales | `piso.3ds` | `white_stucco_02_diff_1k.jpg` | [White Stucco 02](https://polyhaven.com/a/white_stucco_02) |
| Cristales de ventanas y accesos | `piso.3ds` | `modular_factory_facade_windows_diff_1k.jpg` | [Modular Factory Facade](https://polyhaven.com/a/modular_factory_facade) |
| Calzada | `carretera.3ds` | `asphalt_track_diff_1k.jpg` | [Asphalt Track](https://polyhaven.com/a/asphalt_track) |

CarGL busca los archivos en `../../Texturas/` al ejecutarse desde `bin/Release` o `bin/Debug`. Si falta un JPEG se conserva el color del modelo. La casilla «Propiedades → Texturas» activa o desactiva los cuatro mapas.

## Cómo conservar las UV al volver a exportar

En Blender se proyectaron el parque y la carretera desde arriba y las paredes a lo largo de cada fachada y en altura. La imagen se repite aproximadamente cada 6 unidades en el parque, cada 4 en las paredes y 14 veces por tramo de carretera de unas 70 unidades. Así coinciden los extremos de los tramos contiguos.

En los soportales se proyectó el estuco sobre cada cara según el eje dominante de su normal. Así se cubren la curvatura de los arcos, los laterales y el techo del paso. Para las ventanas se eligieron zonas de vidrio del mapa de Poly Haven, sin incluir sus marcos. Los marcos pertenecen al modelo de CarGL.

CarGL distingue tres zonas de U. Mantén los tres vértices de cada triángulo en la misma zona al exportar.

| Zona | Resultado |
| --- | --- |
| U ≥ 0 | Mapa principal del modelo en la unidad 0. El patrón se repite mediante `GL_REPEAT`. |
| −1 < U < 0 | Cristal en la unidad 1. Desplaza la isla UV una unidad a la izquierda. La repetición de la textura recupera las coordenadas del paño de vidrio. |
| U ≤ −1 | Color del modelo. Se usa en la acera, la cubierta y los marcos. |

Para ver el efecto, mira las ventanas del chaflán desde la calle y sube la cámara. El shader añade un tono azul que varía con la dirección reflejada hacia el cielo. El vidrio es opaco y el reflejo es una aproximación. La aplicación no renderiza de nuevo la ciudad.

## Comparación en OpenGL

Capturas del mismo edificio con la cámara y la iluminación en la misma posición en cada fila.

| Anterior | Actual |
| --- | --- |
| ![El estuco se interrumpe en la curva de los soportales](ejemplos/soportales_anterior.jpg) | ![Estuco continuo hasta la parte superior del arco](ejemplos/soportales_actual.jpg) |
| ![Ventanas del color del edificio](ejemplos/ventanas_anterior.jpg) | ![Paños de vidrio con reflejo azulado y marcos originales](ejemplos/ventanas_actual.jpg) |
