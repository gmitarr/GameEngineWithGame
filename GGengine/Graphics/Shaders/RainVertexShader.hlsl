cbuffer CBuf
{
    matrix transform;
    matrix modelView;
};

struct VSOut
{
    float4 position : SV_POSITION;
    float3 color : Color;
    float viewDepth : TEXCOORD0;
};

VSOut main(float3 pos : Position, float3 color : Color)
{
    VSOut output;
    output.position = mul(float4(pos, 1.0f), transform);
    output.color = color;
    output.viewDepth = mul(float4(pos, 1.0f), modelView).z;
    return output;
}