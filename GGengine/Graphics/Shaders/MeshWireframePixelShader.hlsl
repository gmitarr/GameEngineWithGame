struct PSIn
{
    float4 position : SV_POSITION;
};

float4 main(PSIn input) : SV_TARGET
{
    return float4(0.35f, 0.9f, 1.0f, 1.0f);
}