#version 130

in vec4 a_Position;
in vec3 a_Normal;
uniform mat4 u_ProjectionMatrix;
uniform mat4 u_MVMatrix;
uniform int u_Sombreado;

out vec4 v_Vista;
out vec3 v_Normal;
out vec4 v_Gouraud;
flat out vec4 v_Plano;

vec4 iluminar(vec4 vista, vec3 normal);

void main()
{
    v_Vista = u_MVMatrix * a_Position;
    v_Normal = mat3(u_MVMatrix) * a_Normal;
    gl_Position = u_ProjectionMatrix * v_Vista;

    // Phong calcula la luz en el fragmento. Los otros modos comparten el cálculo por vértice.
    if (u_Sombreado != 2) {
        v_Gouraud = iluminar(v_Vista, v_Normal);
        v_Plano = v_Gouraud;
    }
}
