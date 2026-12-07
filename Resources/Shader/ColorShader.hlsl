cbuffer TransformBuffer : register(b0)
{
    matrix World;
    matrix View;
    matrix Projection;
};

struct VS_INPUT
{
    float3 Position : POSITION;
    float4 Color    : COLOR;
};

struct PS_INPUT
{
    float4 Position : SV_POSITION;
    float4 Color    : COLOR;
};

PS_INPUT ColorVS(VS_INPUT input)
{
    PS_INPUT output;

    float4 position = float4(input.Position, 1.0f);
    position = mul(position, World);
    position = mul(position, View);
    position = mul(position, Projection);

    output.Position = position;
    output.Color    = input.Color;
    return output;
}

float4 ColorPS(PS_INPUT input) : SV_TARGET
{
    return input.Color;
}