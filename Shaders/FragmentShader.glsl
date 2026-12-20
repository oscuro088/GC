#version 130

uniform int u_Sombreado;
uniform vec4 u_Color;
uniform bool u_UsarTextura;
uniform sampler2D u_Textura;
in vec4 v_Vista;
in vec3 v_Normal;
in vec2 v_UV;
in vec2 v_Gouraud;
flat in vec2 v_Plano;
out vec4 color;

vec2 iluminar(vec4 vista, vec3 normal);

void main()
{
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

    // En estos tres modelos, U negativa identifica las caras sin textura.
    vec3 base = u_Color.rgb;
    if (u_UsarTextura && v_UV.x >= 0.0)
        base = texture(u_Textura, v_UV).rgb;
    color = vec4(base * luz.x + vec3(luz.y), u_Color.a);
}
