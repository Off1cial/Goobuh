struct VertexOutput{
    float4 position : SV_Position;
    float3 col : COLOR0;
};

VertexOutput main(uint vertex_id : SV_VertexID){
    
    // Default triangle set up for now
    float2 vertices[3] = { float2(-0.5, 0.0), float2(0.5, 0.0), float2(0.0, 0.5)};

    VertexOutput output;
    output.position = float4(vertices[vertex_id], 0.0, 1.0);
    output.col = float3(1.0f, 1.0f, 0.0f);

    return output;
}

