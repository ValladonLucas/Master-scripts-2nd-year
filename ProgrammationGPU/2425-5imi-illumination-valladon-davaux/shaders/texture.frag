#version 330 core

in VertexData
{
    vec3 position_view;
    vec3 normal_view;
    vec3 tangent_view;
    vec3 bitangent_view;
    vec2 texCoord;
    vec3 light_view;
} vsData;

out vec4 color;

uniform sampler2D myTextureSampler;
uniform sampler2D aoTextureSampler; // Ajout de l'uniforme pour la texture AO
uniform sampler2D normalMap;

// n is the normal (should be normalized), 
// light_dir the direction TO the light (should be normalized),
// cam_dir the direction TO the camera (should be normalized),
// color_mat the color of the object for the current fragment,
// color_light the color of the light 
vec3 phong(vec3 n, vec3 light_dir, vec3 cam_dir, vec3 color_mat, vec3 color_light, float ka, float kd, float ks, int shininess, float ao)
{
  n = normalize(n);  // IS IT NEEDED?

  float ambiant = ka*ao;
  float diffuse = kd*clamp(dot(n, light_dir), 0.0, 1.0);
  float specular = ks*pow(clamp(dot(cam_dir, reflect(-light_dir, n)), 0.0, 1.0), shininess);

  return (ambiant + diffuse) * color_mat + specular * color_light;
}

void main()
{
  float ka = 0.2;
  float kd = 0.8;
  float ks = 0.3;
  int shininess = 256;

  vec3 color_mat = texture(myTextureSampler, vsData.texCoord).xyz;
  float ao = texture(aoTextureSampler, vsData.texCoord).r; // Récupération de la valeur AO

  // Chargement de la normale depuis la texture
  vec3 normal_tangent = texture(normalMap, vsData.texCoord).rgb;

  // Conversion de [0, 1] à [-1, 1]
  normal_tangent = normalize(normal_tangent * 2.0 - 1.0);

  // Transformation de l'espace tangent à l'espace vue
  mat3 TBN = mat3(vsData.tangent_view, vsData.bitangent_view, vsData.normal_view);
  vec3 normal_view = normalize(TBN * normal_tangent);


  // Use everything in camera space
  // color = vec4(phong(normalize(vsData.normal_view), normalize(vsData.light_view), -normalize(vsData.position_view),
  //  color_mat, vec3(1.0, 1.0, 1.0), ka, kd, ks, shininess, ao), 1.0);

  color = vec4(phong(normal_view, normalize(vsData.light_view), -normalize(vsData.position_view),
   color_mat, vec3(1.0, 1.0, 1.0), ka, kd, ks, shininess, ao), 1.0);
}