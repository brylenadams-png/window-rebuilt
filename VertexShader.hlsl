cbuffer cbuf : register(b0)
{
    matrix transform; // World / Model matrix
};

struct VSInput
{
    float3 pos : POSITION; // Vertex position input
    float type : TYPE;
};

struct VsOutput// same as GSInput
{
    float3 pixelpos : TEXCOORD0; // World position passed to pixel shader
    float3 posnotr : POSITION; // Original position without transformation // Type of the vertex, e.g., 0 for ground, 1 for wall
    float type : TYPE;
    float4 position : SV_POSITION; // Clip-space position
};

VsOutput main(VSInput input)
{
    VsOutput output;
    output.posnotr = float4(input.pos, 1.0);
    // Transform to world space 
    
    output.pixelpos = input.pos * 100.0f;
    float4 worldPos = mul(float4(input.pos, 1.0f), transform);
    output.position = worldPos;
    output.type = input.type;
    // Output for rasterization


    return output;
}
