cbuffer CBuf
{
    matrix transform;
};

struct VSOut
{
    float4 position : SV_POSITION;
    float3 color : Color;
};

VSOut main(float3 pos : Position, float3 color : Color)
{
    VSOut output;
    output.position = mul(float4(pos, 1.0f), transform);
    output.color = color;
    return output;
}