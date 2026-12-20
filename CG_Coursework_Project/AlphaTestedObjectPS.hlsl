
static const float PI = 3.14159265f;

// DL = Directional Light
// AL = Ambient Light
cbuffer LightBuffer : register(b0)
{
    float AL_INTENSITY;
    float3 AL_COLOUR;
    
    float DL_INTENSITY;
    float3 DL_COLOUR;
    float3 DL_DIRECTION;
};

Texture2D tex : register(t0);
Texture2D normal_map : register(t1);
SamplerState samplerLinear : register(s0);

struct PS_INPUT
{
    float4 Pos : SV_POSITION;
    float3 Normal : NORMAL;
    float4 Tangent : TANGENT;
    float2 TexCoords : TEXCOORD;
};

float4 PS(PS_INPUT input) : SV_Target0
{
    float4 albedo = tex.Sample(samplerLinear, input.TexCoords);
    // Alpha testing
    if (albedo.a < 0.5)
    {
        discard;
    }

    float3 normal = normalize(input.Normal);
    float3 tangent = normalize(input.Tangent.xyz);
    float3 binormal = normalize(cross(normal, tangent));
    binormal = input.Tangent.w * binormal; // Using MikkTSpace 
    
    float3x3 TBN = float3x3(tangent, binormal, normal);
    
    float3 mapNormal = normal_map.Sample(samplerLinear, input.TexCoords).xyz;
    mapNormal = mapNormal * 2.0 - 1.0;
    
    float3 localLightDirection = mul(-DL_DIRECTION, transpose(TBN));
    
    float3 ambient = albedo.xyz * AL_COLOUR * AL_INTENSITY;
    float3 diffuse = (albedo.xyz) * DL_COLOUR * DL_INTENSITY * saturate(dot(mapNormal, localLightDirection));

    return float4(ambient + diffuse, 1.0f);
}