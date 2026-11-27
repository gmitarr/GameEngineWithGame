struct PSIn
{
    float4 position : SV_POSITION;
    float2 texcoord : TEXCOORD0;
    float3 normal : NORMAL;
};

float4 main(PSIn input) : SV_Target
{
    float3 normal = normalize(input.normal);
    float3 lightDirection = normalize(float3(-0.35f, 0.75f, -0.55f));
    float diffuse = saturate(dot(normal, -lightDirection));
    float3 baseColor = float3(0.62f, 0.58f, 0.50f);
    float3 ambient = baseColor * 0.25f;
    return float4(ambient + baseColor * diffuse, 1.0f);
}
