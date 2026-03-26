struct VSInput
{
    float3 pos : POSITION; // fullscreen triangle in NDC
};

struct VSOutput
{
    float4 pos : SV_POSITION;
    float3 dir : TEXCOORD0; // rotated direction vector
};

cbuffer BGConstantBuffer : register(b0)
{
    float4x4 rotation; // player rotation matrix
    float aspect;
    float3 sunDir; // direction of the sun in world or view space
    float sunIntensity;
};

VSOutput main(VSInput input)
{
    VSOutput output;

    // Fullscreen triangle passes directly through to clip space
    output.pos = float4(input.pos, 1.0f);

    // Direction in view space (simple version, assumes square aspect)
    float3 dir = float3(input.pos.x, input.pos.y, 1.0f);

    // Rotate the direction by player orientation
    float3 rotated = mul(rotation, float4(dir, 0.0f)).xyz;
    output.dir = normalize(rotated);

    return output;
}
