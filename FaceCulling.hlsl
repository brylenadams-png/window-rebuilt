struct Vertex
{
    float3 pos;
};

StructuredBuffer<Vertex> vertices : register(t0);
StructuredBuffer<uint3> triangles : register(t1);

RWStructuredBuffer<uint> visibleTriangles : register(u0);


[numthreads(64, 1, 1)]
void main(uint3 DTid : SV_DispatchThreadID)
{
    uint triID = DTid.x;

    if (triID >= triangles.Length)
        return;

    uint3 idx = triangles[triID];
    float3 v0 = vertices[idx.x].pos;
    float3 v1 = vertices[idx.y].pos;
    float3 v2 = vertices[idx.z].pos;

    // Compute face normal (in view space, so camera is at 0,0,0 looking along -Z)
    float3 edge1 = v1 - v0;
    float3 edge2 = v2 - v0;
    float3 normal = normalize(cross(edge1, edge2));

    // Camera is looking down -Z axis in view space
    float facing = dot(normal, float3(0, 0, -1));

    if (facing < 0.0f)
    {
        // Backface -> cull
        return;
    }

    // Keep the triangle (store its index)
    uint dstIndex = triID;
    visibleTriangles[dstIndex] = triID;
}
