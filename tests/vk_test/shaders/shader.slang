struct VSInput
{
    float3 position : POSITION;
    float3 normal   : NORMAL;
    float2 uv       : TEXCOORD0;
    float3 color    : COLOR0;
};

struct VSOutput
{
    float4 position : SV_Position;
    float3 normal   : NORMAL;
    float2 uv       : TEXCOORD0;
    float3 color    : COLOR0;
};

struct SceneUBO
{
    float4x4 view;
    float4x4 proj;
};

struct ObjectUBO
{
    float4x4 model;
};

[[vk::binding(0, 0)]]
ConstantBuffer<SceneUBO> scene;

[[vk::binding(0, 1)]]
ConstantBuffer<ObjectUBO> object;

[[vk::binding(0, 2)]]
Texture2D    albedo;

[[vk::binding(1, 2)]]
SamplerState albedoSampler;

[shader("vertex")]
VSOutput vertexMain(VSInput input)
{
    VSOutput output;

    float4 localPos = float4(input.position, 1.0);
    float4 worldPos = mul(object.model, localPos);
    float4 viewPos  = mul(scene.view, worldPos);
    output.position = mul(scene.proj, viewPos);

    output.normal = normalize(mul((float3x3)object.model, input.normal));
    output.uv     = input.uv;
    output.color  = input.color;
    return output;
}

[shader("fragment")]
float4 fragmentMain(VSOutput input) : SV_Target
{
    float4 texColor = albedo.Sample(albedoSampler, input.uv);
    return texColor * float4(input.color, 1.0);
}