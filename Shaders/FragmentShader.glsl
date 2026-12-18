#version 130

uniform int u_Sombreado;
in vec4 v_Vista;
in vec3 v_Normal;
in vec4 v_Gouraud;
flat in vec4 v_Plano;
out vec4 color;

vec4 iluminar(vec4 vista, vec3 normal);

void main()
{
    if (u_Sombreado == 4)
        color = vec4(0.0, 0.0, 0.0, 1.0);
    else if (u_Sombreado == 1)
        color = v_Plano; // flat mantiene un solo color en todo el triángulo.
    else if (u_Sombreado == 2 || u_Sombreado == 3)
        color = iluminar(v_Vista, v_Normal);
    else
        color = v_Gouraud;
}
