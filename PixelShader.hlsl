struct PSInput
{
    float3 pixelpos : TEXCOORD0; // World-space position from VS
    float3 normal : NORMAL;
    float type : TEXCOORD2;
    float4 position : SV_POSITION; // Clip-space position
};

struct PSOutput
{
    float4 color : SV_Target;
};

Texture2D myTexture : register(t0);
SamplerState mySampler : register(s0);

//StructuredBuffer<uint> BlockTypes : register(t11);

PSOutput main(PSInput input)
{
    PSOutput output;

    // pick UVs depending on face normal
    float2 uv;
    if (abs(input.normal.y) > 0.5f)
        uv = frac(input.pixelpos.xz / 160.0f);
    else if (abs(input.normal.x) > 0.5f)
        uv = frac(input.pixelpos.zy / 160.0f);
    else
        uv = frac(input.pixelpos.xy / 160.0f);

    uv /= 64.01f;

    // Compute voxel position
    uint3 voxelPos = uint3(floor(input.pixelpos / 160.0f));
   

  
    uv = float2(
        uv.x + (input.type/64.0f -1.0f/64.0f),
        uv.y + 63.0f / 64.0f
    );

    output.color = myTexture.Sample(mySampler, uv);
    //output.color = float4(uv, 0.0f, 1.0f);// pink
    return output;
}
