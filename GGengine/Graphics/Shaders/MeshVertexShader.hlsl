cbuffer CBuf
{
    matrix transform;
};

struct VSOut
{
    float4 position : SV_POSITION;
    float2 texcoord : TEXCOORD0;
    float3 normal : NORMAL;
};

VSOut main(float3 pos : Position, float2 texcoord : Texcoord, float3 normal : Normal)
{
    VSOut output;
    output.position = mul(float4(pos, 1.0f), transform);
    output.texcoord = texcoord;
    output.normal = normal;
    return output;
}
