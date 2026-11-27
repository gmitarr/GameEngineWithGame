struct PSIn
{
    float4 position : SV_POSITION;
    float2 texcoord : TEXCOORD0;
    float3 normal : NORMAL;
};

cbuffer LightBuffer : register(b1)
{
    float4 directionAmbient;
    float4 colorIntensity;
};

float4 main(PSIn input) : SV_Target
{
    float3 normal = normalize(input.normal);
    float diffuse = saturate(dot(normal, normalize(directionAmbient.xyz)));
    float3 baseColor = float3(0.62f, 0.58f, 0.50f);
    float3 lighting = directionAmbient.w + colorIntensity.rgb * colorIntensity.w * diffuse;
    return float4(baseColor * lighting, 1.0f);
}
