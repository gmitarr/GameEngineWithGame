cbuffer CBuf
{
    matrix transform;
    matrix modelView;
};

struct VSOut
{
    float4 position : SV_POSITION;
    float4 color : Color;
    float2 texcoord : TEXCOORD0;
    float softness : TEXCOORD1;
    float viewDepth : TEXCOORD2;
};

VSOut main(float3 pos : Position, float4 color : Color,
           float2 texcoord : Texcoord, float softness : Softness)
{
    VSOut output;
    output.position = mul(float4(pos, 1.0f), transform);
    output.color = color;
    output.texcoord = texcoord;
    output.softness = softness;
    output.viewDepth = mul(float4(pos, 1.0f), modelView).z;
    return output;
}