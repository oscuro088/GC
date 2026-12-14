attribute vec4 a_Position;
attribute vec3 a_Normal;

uniform mat4 u_ProjectionMatrix;
uniform mat4 u_MVMatrix;
uniform mat4 u_InvVista;
uniform vec4 u_Color;
uniform bool u_Referencia;
uniform float u_Ambiente;
uniform vec4 u_Luces[3];  // XYZ en la escena e intensidad en W

varying vec4 v_Color;

void main()
{
    vec4 vista = u_MVMatrix * a_Position;
    gl_Position = u_ProjectionMatrix * vista;
    v_Color = u_Color;
    if (u_Referencia) return;

    // Iluminar en coordenadas globales para que el zoom no cambie las distancias.
    vec3 P = (u_InvVista * vista).xyz;
    vec3 N = normalize((u_InvVista * (u_MVMatrix * vec4(a_Normal, 0.0))).xyz);

    // En proyección paralela la dirección de observación es común a toda la escena.
    vec3 haciaOjo = -vista.xyz;
    if (u_ProjectionMatrix[3][3] == 1.0)
        haciaOjo = vec3(-u_ProjectionMatrix[2][0] / u_ProjectionMatrix[0][0],
                        -u_ProjectionMatrix[2][1] / u_ProjectionMatrix[1][1], 1.0);
    vec3 V = normalize((u_InvVista * vec4(haciaOjo, 0.0)).xyz);

    vec3 color = u_Color.rgb * u_Ambiente;
    for (int i = 0; i < 3; ++i) {
        vec3 luz = u_Luces[i].xyz - P;
        float d2 = dot(luz, luz);
        if (u_Luces[i].w == 0.0 || d2 == 0.0) continue;

        vec3 L = normalize(luz);
        float difusa = dot(N, L);
        if (difusa > 0.0) {
            float especular = pow(max(dot(reflect(-L, N), V), 0.0), 24.0);
            float intensidad = u_Luces[i].w / (1.0 + 0.00025 * d2);
            color += intensidad * (u_Color.rgb * difusa + vec3(0.65 * especular));
        }
    }
    v_Color = vec4(color, u_Color.a);
}
