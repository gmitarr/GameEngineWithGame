cbuffer CBuf
{
    matrix transform;
    matrix modelView;
};

struct VSOut
{
    float4 position : SV_POSITION;
    float2 texcoord : TEXCOORD0;
    float3 normal : NORMAL;
    float viewDepth : TEXCOORD1;
};

VSOut main(float3 pos : Position, float2 texcoord : Texcoord, float3 normal : Normal)
{
    VSOut output;
    output.position = mul(float4(pos, 1.0f), transform);
    output.texcoord = texcoord;
    output.normal = normal;
    output.viewDepth = mul(float4(pos, 1.0f), modelView).z;
    return output;
}
