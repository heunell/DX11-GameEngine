cbuffer TransformBuffer : register(b0)
{
    matrix World;
    matrix View;
    matrix Projection;
};

cbuffer ColliderBuffer : register(b2)
{
    float4 Color;
};

float4 ColliderVS(float3 position : POSITION) : SV_POSITION
{
    float4 output = float4(position, 1.0f);
    output = mul(output, World);
    output = mul(output, View);
    output = mul(output, Projection);
    return output;
}

float4 ColliderPS() : SV_TARGET
{
    return Color;
}