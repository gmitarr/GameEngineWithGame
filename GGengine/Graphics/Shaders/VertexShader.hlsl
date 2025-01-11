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
struct VS_OUTPUT
{
    float4 pos : SV_Position; // Output position
    float3 color : COLOR;     // Output color
};

VS_OUTPUT main(VS_INPUT input)
{
    VS_OUTPUT output;
    output.pos = float4(input.pos, 0.0f, 1.0f); // Pass through position
    output.color = input.color; // Pass through color
    return output;
}