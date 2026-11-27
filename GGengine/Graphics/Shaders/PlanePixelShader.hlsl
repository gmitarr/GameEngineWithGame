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
    float3 groundColor = float3(0.18f, 0.34f, 0.12f);
    return float4(groundColor * (0.45f + diffuse * 0.55f), 1.0f);
}
