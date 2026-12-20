#version 130

uniform int u_Sombreado;
uniform vec4 u_Color;
uniform bool u_UsarTextura;
uniform sampler2D u_Textura, u_Cristal;
uniform bool u_HayCristal;
in vec4 v_Vista;
in vec3 v_Normal;
in vec2 v_UV;
in vec2 v_Gouraud;
flat in vec2 v_Plano;
out vec4 color;

uniform mat4 u_InvVista;
vec3 direccionObservador(vec4 vista);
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

    // U positiva o cero usa el mapa principal. Entre -1 y 0 se reserva para el cristal.
    vec3 base = u_Color.rgb;
    if (u_UsarTextura && v_UV.x >= 0.0)
        base = texture(u_Textura, v_UV).rgb;
    else if (u_UsarTextura && u_HayCristal && v_UV.x > -1.0) {
        // El cristal toma un tono azulado al reflejar la parte alta del cielo.
        vec3 N = normalize(mat3(u_InvVista) * v_Normal);
        vec3 R = reflect(-direccionObservador(v_Vista), N);
        float cielo = smoothstep(-0.12, 0.24, R.y);
        base = texture(u_Cristal, v_UV).rgb * vec3(0.72, 1.0, 1.15) + cielo * vec3(0.13, 0.26, 0.36);
    }
    color = vec4(base * luz.x + vec3(luz.y), u_Color.a);
}
