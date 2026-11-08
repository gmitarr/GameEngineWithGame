struct PSIn
{
    float4 position : SV_POSITION;
    float3 color : Color;
};

float4 main(PSIn input) : SV_Target
{
    return float4(input.color, 1.0f);
}