#version 130

uniform mat4 u_ProjectionMatrix;
uniform mat4 u_InvVista;

uniform vec3 u_Material;  // kd, ks y exponente
uniform bool u_Referencia;
uniform int u_Sombreado;
uniform float u_Ambiente;
uniform vec4 u_Luces[3];  // XYZ en la escena e intensidad en W

vec3 direccionObservador(vec4 vista)
{
    // En proyección paralela la dirección de observación es común a toda la escena.
    vec3 haciaOjo = -vista.xyz;
    if (u_ProjectionMatrix[3][3] == 1.0)
        haciaOjo = vec3(-u_ProjectionMatrix[2][0] / u_ProjectionMatrix[0][0],
                        -u_ProjectionMatrix[2][1] / u_ProjectionMatrix[1][1], 1.0);
    return normalize((u_InvVista * vec4(haciaOjo, 0.0)).xyz);
}

// X multiplica el color base. Y añade el brillo blanco.
vec2 iluminar(vec4 vista, vec3 normal)
{
    if (u_Referencia) return vec2(1.0, 0.0);

    // Iluminar en coordenadas globales para que el zoom no cambie las distancias.
    vec3 P = (u_InvVista * vista).xyz;
    vec3 N = normalize(mat3(u_InvVista) * normal);

    vec3 V = direccionObservador(vista);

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
        }
    }
    if (u_Sombreado == 3) {
        // Cuatro bandas de luz directa conservando el color de la carrocería.
        float nivel = floor(min(difusaTotal + brillo, 1.0) * 3.0 + 0.5) / 3.0;
        return vec2(u_Ambiente + nivel, 0.0);
    }
    return vec2(u_Ambiente + difusaTotal, brillo);
}
