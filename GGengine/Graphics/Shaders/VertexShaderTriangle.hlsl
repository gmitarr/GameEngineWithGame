


struct VSOut
{
    // SV_Position ist immer float4
    // float2 pos : SV_POSITION; <- geht nicht
    float4 pos : SV_POSITION;
    float3 color : COLOR;
};

VSOut main(float2 position : Position, float3 color : Color) 
{
    VSOut output;
    output.pos = float4(position, 0.0f, 1.0f);
    output.color = color;
    return output;
}


// struct VSOut
// {
//     float4 pos : SV_POSITION;
//     float3 color : COLOR;
// };

// VSOut main(float2 position : POSITION, float3 color : COLOR)
// {
//     VSOut output;
//     output.pos = float4(position, 0.0f, 1.0f);
//     output.color = color;
//     return output;
// }



// //EINFARBIGES TRIANGLE
// float4 main(float2 pos : Position) : SV_POSITION
// {
//     return float4(pos, 0.0f, 1.0f);
// }