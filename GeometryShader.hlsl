
struct GSInput//same as VsOutput 
{ 
    float3 pixelpos : TEXCOORD0; 
    float3 posnotr : POSITION;  // Type of the vertex, e.g., 0 for ground, 1 for wall
    float type : TYPE;
    float4 position : SV_POSITION;
}; 
struct GSOutput//same as PSInput 
{ 
    float3 pixelpos : TEXCOORD0;
    float3 normal : NORMAL;// Type of the vertex, e.g., 0 for ground, 1 for wall
    float type : TEXCOORD0;
    float4 position : SV_POSITION;
};

[maxvertexcount(3)]
void main(triangle GSInput input[3], inout TriangleStream<GSOutput> TriStream)
{
    // Compute face normal
    float3 edge1 = input[1].posnotr - input[0].posnotr;
    float3 edge2 = input[2].posnotr - input[0].posnotr;
    float3 normal = normalize(cross(edge1, edge2));
  
    
       
    for (int i = 0; i < 3; i++)
    {
        GSOutput output;
        output.pixelpos = input[i].pixelpos;
        output.position = input[i].position;
        output.normal = normal;
        output.type = input[i].type;
        TriStream.Append(output);
    }

    TriStream.RestartStrip();
}
