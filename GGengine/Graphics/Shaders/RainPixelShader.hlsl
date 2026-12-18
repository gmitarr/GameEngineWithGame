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
    float4 color : Color;
    float2 texcoord : TEXCOORD0;
    float softness : TEXCOORD1;
    float viewDepth : TEXCOORD2;
};

float4 main(PSIn input) : SV_TARGET
{
    float edgeDistance = abs(input.texcoord.x * 2.0f - 1.0f);
    float softEdge = max(input.softness * 0.85f, 0.08f);
    float horizontalFade = 1.0f - smoothstep(1.0f - softEdge, 1.0f, edgeDistance);
    float verticalFade = smoothstep(0.0f, 0.12f, input.texcoord.y) *
                         (1.0f - smoothstep(0.84f, 1.0f, input.texcoord.y));
    float fog = fogEnabled * saturate((input.viewDepth - fogStart) / max(fogEnd - fogStart, 0.001f));
    float3 color = lerp(input.color.rgb, fogColor.rgb, fog);
    float alpha = input.color.a * horizontalFade * verticalFade;
    return float4(color, alpha);
}