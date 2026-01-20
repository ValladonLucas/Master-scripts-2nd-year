#version 330 core

layout (location = 0) in vec3 position;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec4 tangent;
layout (location = 3) in vec2 texcoord;

out VertexData
{
    vec3 position_view; //position in camera space
    vec3 normal_view; //normal in camera space
    vec3 tangent_view; //tangent in camera space
    vec3 bitangent_view; //bitangent in camera space
    vec2 texCoord; //texture coordinate
    vec3 light_view; // light direction in camera space
} vsData;

uniform mat4 Model;
uniform mat4 View;
uniform mat4 Perspective;

// Ajout de la carte de hauteur
uniform sampler2D displacementMap;

uniform vec3 light_pos;
uniform vec3 light_pos2;
uniform vec3 light_pos3;

void main()
{
    // Displace the vertex along the normal
    float height = texture(displacementMap, texcoord).r;
    vec3 displacedPosition = position + normal * height * 0.2;

    gl_Position = Perspective * View * Model * vec4(displacedPosition, 1.0);

    // Send all information in camera space
    vsData.position_view = (View * Model * vec4(displacedPosition, 1.0)).xyz;
    // For explanation https://www.lighthouse3d.com/tutorials/glsl-12-tutorial/the-normal-matrix/
    vsData.normal_view = (transpose(inverse(View * Model)) * vec4(normal, 0.0)).xyz;
    vsData.tangent_view = normalize((View * Model * vec4(tangent.xyz, 0.0)).xyz);
    vsData.bitangent_view = normalize(cross(vsData.tangent_view, vsData.normal_view) * tangent.w);

    vsData.texCoord = texcoord;

    vec3 light_pos_view = (View * vec4(light_pos, 1.0)).xyz;
    vsData.light_view = normalize(light_pos_view - vsData.position_view);

    // vec3 light_pos2_view = (View * vec4(light_pos2, 1.0)).xyz;
    // vsData.light2_view = normalize(light_pos2_view - vsData.position_view);

    // vec3 light_pos3_view = (View * vec4(light_pos3, 1.0)).xyz;
    // vsData.light3_view = normalize(light_pos3_view - vsData.position_view);


    vec3 b = normalize(cross(vsData.tangent_view, vsData.normal_view) * tangent.w);
    // Matrice de passage du repere view au repere tangant
    mat3 TBN = transpose(mat3(vsData.tangent_view, b, vsData.normal_view));
}