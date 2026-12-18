struct PSIn
{
    float4 position : SV_POSITION;
    float viewDepth : TEXCOORD1;
};

cbuffer FogBuffer : register(b2)
{
    float4 fogColor;
    float fogStart;
    float fogEnd;
    float fogEnabled;
    float fogPadding;
};

float4 main(PSIn input) : SV_TARGET
{
    float fog = fogEnabled * saturate((input.viewDepth - fogStart) / max(fogEnd - fogStart, 0.001f));
    return float4(lerp(float3(0.35f, 0.9f, 1.0f), fogColor.rgb, fog), 1.0f);
}