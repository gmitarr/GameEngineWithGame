/** Note that no values are passed in parantheses means 
*   the position of the pixel is not needed in the pixel 
*   Shader. It just sets the color of each pixel */
    //maybe we dont need passed values cause we are outputting 
    //one color

float4 main() : SV_Target
{
    return float4(0.5f, 1.0f, 1.0f, 1.0f); // Light cyan color with full opacity
}