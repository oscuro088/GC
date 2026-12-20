# Mapas de color de CarGL

Los tres JPEG de 1024 × 1024 píxeles proceden de [Poly Haven](https://polyhaven.com/license) y tienen licencia CC0. El apartado 1.15 utiliza el mapa de color difuso de cada material.

| Superficie | Modelo | Mapa de color | Fuente |
| --- | --- | --- | --- |
| Suelo del parque | `parque.3ds` | `brown_mud_leaves_01_diff_1k.jpg` | [Brown Mud Leaves 01](https://polyhaven.com/a/brown_mud_leaves_01) |
| Fachadas | `piso.3ds` | `white_stucco_02_diff_1k.jpg` | [White Stucco 02](https://polyhaven.com/a/white_stucco_02) |
| Calzada | `carretera.3ds` | `asphalt_track_diff_1k.jpg` | [Asphalt Track](https://polyhaven.com/a/asphalt_track) |

CarGL busca los archivos en `../../Texturas/` al ejecutarse desde `bin/Release` o `bin/Debug`. Si falta un JPEG se conserva el color del modelo. La casilla «Propiedades → Texturas» activa o desactiva los tres mapas.

## Cómo conservar las UV al volver a exportar

En Blender se proyectaron el parque y la carretera desde arriba y las paredes a lo largo de cada fachada y en altura. La imagen se repite aproximadamente cada 6 unidades en el parque, cada 4 en las paredes y 14 veces por tramo de carretera de unas 70 unidades. Así coinciden los extremos de los tramos contiguos.

En estos tres modelos se reservó la parte negativa de U para las caras que conservan el color original, como los cristales, la cubierta y la acera. Al editar el mapa UV, mantén los tres vértices de cada triángulo al mismo lado de U = 0. Para las caras con textura, usa U mayor o igual que cero. Las coordenadas que sobrepasan 1 repiten la imagen mediante `GL_REPEAT`.
