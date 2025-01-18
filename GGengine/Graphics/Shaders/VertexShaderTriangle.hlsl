struct VSOutput
{
    float4 pos : SV_POSITION; // Position to the rasterizer
};

VSOutput main(float2 pos : POSITION)
{
    VSOutput output;
    output.pos = float4(pos, 0.0f, 1.0f);
    return output;
}