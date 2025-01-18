
// MEHRFARBIGES TRIANGLE
// Wichtig ist die unten aufgeführte Reihenfolge der Parameter
float4 main(float2 position : Position, float3 color : Color) : SV_TARGET
{
    return float4(color, 1.0f); // Return the interpolated color
}



// EINFARBIGES TRIANGLE
// float4 main() : SV_TARGET
// {
//     return float4(1.0f, 1.0f, 1.0f, 1.0f); // Return the interpolated color
// }
