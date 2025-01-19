// Additional constant buffer for single colored Cube faces (new DrawTestTriangle())

cbuffer CBuf
{
    float4 face_colors[6];
};

float4 main(uint tid : SV_PrimitiveID) : SV_Target
{
    return face_colors[tid / 2];
}

// Interfering colors used with old DrawTestCube() function
// struct PS_INPUT
// {
//     float3 color : COLOR;     // Interpolated color from the vertex shader
//     float4 pos : SV_Position; // Position of the fragment (not used in this case, but required)
// };

// float4 main(PS_INPUT input) : SV_Target
// {
//     return float4(input.color, 1.0f); // Return the interpolated color
// }