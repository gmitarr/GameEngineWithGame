cbuffer Transform : register(b0)
{
    matrix view;
    matrix projection;
};

/** Input data for the vertex Shader
*
*/
struct VS_INPUT
{
    float2 pos : POSITION; // Input position
    float3 color : COLOR;  // Input color
};

/** Output data from the vertex Shader
* Includes the transformed position of the vertex and any interpolated
* data that needs to be passed to the pixel shader, such as color.
*/
struct PS_INPUT
{
    float4 pos : SV_Position; // Output position
    float3 color : COLOR;     // Output color
};

PS_INPUT main(VS_INPUT input)
{
    PS_INPUT output;
    output.pos = float4(input.pos, 0.0f, 1.0f); // Pass through position
    output.color = input.color; // Pass through color
    return output;
}