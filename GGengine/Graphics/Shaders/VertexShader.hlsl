/** Input data for the vertex Shader
*
*/
struct VS_INPUT
{
    float3 pos : POSITION; // Input position
    float3 color : COLOR;  // Input color
};

cbuffer CBuffer
{
    // use row major because HLSL uses column major by default
    // the CPUs C++ coded matrices are row major
     matrix transform;
}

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
    // float4 expects 4 values meaning if i pass a float3 i only need the structure + 1 additional value. Thats 1.0f here.
    output.pos = mul(float4(input.pos, 1.0f), transform); // Transform the position
    output.color = input.color; // Pass through color
    return output;
}