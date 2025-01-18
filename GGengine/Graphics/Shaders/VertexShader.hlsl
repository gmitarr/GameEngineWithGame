// /** Input data for the vertex Shader */
// struct VS_INPUT
// {
//     float3 pos : Position;  // Input position (corrected capitalization)
//     float3 color : Color;   // Input color (corrected capitalization)
// };

// cbuffer CBuffer
// {
//     // Use row-major because HLSL uses column-major by default.
//     // The CPU's C++ coded matrices are row-major. 
//     // Currently not used..?
//     matrix transform;
// };

// /** Output data from the vertex Shader
// * Includes the transformed position of the vertex and any interpolated
// * data that needs to be passed to the pixel shader, such as color.
// */
// struct VS_OUTPUT
// {
//     float3 color : COLOR;     // Output color (corrected capitalization)
//     float4 pos : SV_Position; // Output position (corrected capitalization)
// };

// VS_OUTPUT main(VS_INPUT input)
// {
//     VS_OUTPUT output;
//     // Transform the position using the provided matrix
//     output.pos = mul(float4(input.pos, 1.0f), transform); // Transform the position
//     output.color = input.color; // Pass through the color to the pixel shader
//     return output;
// }


struct VSOut
{
    float3 color : Color;
    float4 pos : SV_POSITION;
};

cbuffer CBuf 
{
    matrix transform;
};

VSOut main(float3 pos : Position, float3 color : Color)
{
    VSOut vso;
    vso.pos = mul(float4(pos, 1.0f), transform);
    vso.color = color;
    return vso;
}