cbuffer TransformBuffer : register(b0)
{
    matrix World;
    matrix View;
    matrix Projection;
};

cbuffer Animation2DBuffer : register(b1)
{
    float2 StartUV;
    float2 EndUV;
};

Texture2D    DiffuseTexture : register(t0);
SamplerState PointSampler   : register(s0);

struct VS_INPUT
{
    float3 Position : POSITION;
    float2 UV       : TEXCOORD;
};

struct PS_INPUT
{
    float4 Position : SV_POSITION;
    float2 UV       : TEXCOORD;
};

PS_INPUT SpriteVS(VS_INPUT input)
{
    PS_INPUT output;

    float4 position = float4(input.Position, 1.0f);
    position = mul(position, World);
    position = mul(position, View);
    position = mul(position, Projection);

    output.Position = position;
    output.UV       = lerp(StartUV, EndUV, input.UV);
    return output;
}

float4 SpritePS(PS_INPUT input) : SV_TARGET
{
    return DiffuseTexture.Sample(PointSampler, input.UV);
}