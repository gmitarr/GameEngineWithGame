// New Example of old DrawTestCube() with solid colors

cbuffer CBuf 
{
    matrix transform;
};

float4 main(float3 pos : Position) : SV_POSITION
{
    return mul(float4(pos, 1.0f), transform);
}

// // Example of old DrawTestCube() with interferring colors
// struct VSOut
// {
//     float3 color : Color;
//     float4 pos : SV_POSITION;
// };

// cbuffer CBuf 
// {
//     matrix transform;
// };

// VSOut main(float3 pos : Position, float3 color : Color)
// {
//     VSOut vso;
//     vso.pos = mul(float4(pos, 1.0f), transform);
//     vso.color = color;
//     return vso;
// }