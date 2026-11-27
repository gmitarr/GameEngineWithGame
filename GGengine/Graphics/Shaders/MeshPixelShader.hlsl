Texture2D diffuseTexture : register(t0);
SamplerState diffuseSampler : register(s0);

cbuffer LightBuffer : register(b1)
{
    float4 directionAmbient;
    float4 colorIntensity;
};

struct PSIn
{
    float4 position : SV_POSITION;
    float2 texcoord : TEXCOORD0;
    float3 normal : NORMAL;
};

float4 main(PSIn input) : SV_Target
{
    float3 normal = normalize(input.normal);
    float diffuse = saturate(dot(normal, normalize(directionAmbient.xyz)));
    float3 baseColor = diffuseTexture.Sample(diffuseSampler, input.texcoord).rgb;
    float3 lighting = directionAmbient.w + colorIntensity.rgb * colorIntensity.w * diffuse;
    return float4(baseColor * lighting, 1.0f);
}
