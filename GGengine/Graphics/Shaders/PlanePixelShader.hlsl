Texture2D diffuseTexture : register(t0);
SamplerState diffuseSampler : register(s0);

cbuffer FogBuffer : register(b2)
{
    float4 fogColor;
    float fogStart;
    float fogEnd;
    float fogEnabled;
    float fogPadding;
};

struct PSIn
{
    float4 position : SV_POSITION;
    float2 texcoord : TEXCOORD0;
    float3 normal : NORMAL;
    float viewDepth : TEXCOORD1;
};

float4 main(PSIn input) : SV_Target
{
    float3 normal = normalize(input.normal);
    float3 lightDirection = normalize(float3(-0.35f, 0.75f, -0.55f));
    float diffuse = saturate(dot(normal, -lightDirection));
    float3 groundColor = diffuseTexture.Sample(diffuseSampler, input.texcoord).rgb;
    float3 litColor = groundColor * (0.45f + diffuse * 0.55f);
    float fog = fogEnabled * saturate((input.viewDepth - fogStart) / max(fogEnd - fogStart, 0.001f));
    return float4(lerp(litColor, fogColor.rgb, fog), 1.0f);
}
