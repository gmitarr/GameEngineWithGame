struct PSIn
{
    float4 position : SV_POSITION;
    float3 color : Color;
    float viewDepth : TEXCOORD0;
};

cbuffer FogBuffer : register(b2)
{
    float4 fogColor;
    float fogStart;
    float fogEnd;
    float fogEnabled;
    float fogPadding;
};

float4 main(PSIn input) : SV_Target
{
    float fog = fogEnabled * saturate((input.viewDepth - fogStart) / max(fogEnd - fogStart, 0.001f));
    return float4(lerp(input.color, fogColor.rgb, fog), 1.0f);
}