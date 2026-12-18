Texture2D diffuseTexture : register(t0);
SamplerState diffuseSampler : register(s0);

cbuffer LightBuffer : register(b1)
{
    float4 directionAmbient;
    float4 colorIntensity;
};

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
    float diffuse = saturate(dot(normal, normalize(directionAmbient.xyz)));
    float3 baseColor = diffuseTexture.Sample(diffuseSampler, input.texcoord).rgb;
    float3 lighting = directionAmbient.w + colorIntensity.rgb * colorIntensity.w * diffuse;
    float3 litColor = baseColor * lighting;
    float fog = fogEnabled * saturate((input.viewDepth - fogStart) / max(fogEnd - fogStart, 0.001f));
    return float4(lerp(litColor, fogColor.rgb, fog), 1.0f);
}
