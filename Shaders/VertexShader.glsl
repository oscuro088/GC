#version 130

in vec4 a_Position;
in vec3 a_Normal;
in vec2 a_UV;
uniform mat4 u_ProjectionMatrix;
uniform mat4 u_MVMatrix;
uniform int u_Sombreado;
uniform vec2 u_Borde;

out vec4 v_Vista;
out vec3 v_Normal;
out vec2 v_UV;
out vec2 v_Gouraud;
flat out vec2 v_Plano;

vec2 iluminar(vec4 vista, vec3 normal);

void main()
{
    v_UV = a_UV;
    v_Vista = u_MVMatrix * a_Position;
    v_Normal = mat3(u_MVMatrix) * a_Normal;
    gl_Position = u_ProjectionMatrix * v_Vista;

    if (u_Sombreado == 4) {
        // Desplazar la silueta hacia fuera sin variar su profundidad.
        vec2 n = (u_ProjectionMatrix * vec4(v_Normal, 0.0)).xy;
        gl_Position.xy += u_Borde * gl_Position.w * n / max(length(n), 0.00001);
    } else if (u_Sombreado < 2) {
        v_Gouraud = iluminar(v_Vista, v_Normal);
        v_Plano = v_Gouraud;
    }
}
