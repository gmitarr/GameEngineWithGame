

struct PS_INPUT
{
    float4 Position : SV_POSITION;
    // // ! CAREFUL ! its float3 therefore we pass one additional value to return
    // float3 Color : COLOR;
};

float4 main(PS_INPUT input) : SV_TARGET
{
    return float4(1.0f, 1.0f, 1.0f, 1.0f); // Return the interpolated color
}
