Texture2D diffuseTexture : register(t0);
SamplerState diffuseSampler : register(s0);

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
    float3 groundColor = diffuseTexture.Sample(diffuseSampler, input.texcoord).rgb;
    return float4(groundColor * (0.45f + diffuse * 0.55f), 1.0f);
}
