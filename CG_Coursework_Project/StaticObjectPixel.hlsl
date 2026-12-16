
cbuffer AmbientLightBuffer : register(b0)
{
    float INTENSITY;
    float3 COLOUR;
    float3 DIRECTION;
};

Texture2D tex : register(t0);
SamplerState samplerLinear : register(s0);

struct PS_INPUT
{
    float4 Pos : SV_POSITION;
    float3 Normal : NORMAL;
    float3 Tangent : TANGENT;
    float2 TexCoords : TEXCOORD;
};

float4 PS(PS_INPUT input) : SV_Target0
{
    float4 albedo = tex.Sample(samplerLinear, input.TexCoords);
    
    float3 NormalDotDirection = dot(-input.Normal, DIRECTION);
    
    float3 lit = albedo.rgb * INTENSITY * COLOUR * NormalDotDirection;
    
    return float4(lit, 1.0);
}