struct PS_INPUT
{
    float4 pos : SV_Position; // Input position
    float3 color : COLOR;     // Input color
};

float4 main(PS_INPUT input) : SV_Target
{
    return float4(input.color, 1.0f); // Use the interpolated color
}