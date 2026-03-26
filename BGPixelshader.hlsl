TextureCube skyTex : register(t0);
SamplerState skySampler : register(s0);

struct PSInput
{
    float4 pos : SV_POSITION;
    float3 dir : TEXCOORD0;
};

cbuffer BGConstantBuffer : register(b0)
{
    float4x4 rotation;
    float aspect;
    float3 sunDir;
    float  sunIntensity;
};

float4 main(PSInput input) : SV_TARGET
{
    float3 dir = normalize(input.dir);

    // --- Base sky color (or sample cubemap) ---
    float3 skyColor = float3(0.35, 0.55, 0.9); // light blue sky
    //skyColor = lerp(float3(0.0, 0.0, 0.0), skyColor, saturate(dir.y * 0.5 + 0.5));

    // --- Sun intensity falloff ---
    float sunBrightness = 0.5;     // how bright the sun core is
    float3 sunDir = normalize(float3(0.3f, 0.5f, 0.8f));
    // --- Dot between direction and sun direction ---
    float dotToSun = dot(dir, normalize(sunDir))-.5f;

    // --- Core and halo ---
 

    // --- Add glowing effect ---
   
    float3 color = float3(dotToSun * sunBrightness, 0.0f, 0.0f);

    return float4(color, 1.0);
}
