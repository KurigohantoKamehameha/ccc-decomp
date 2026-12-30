// Draws the game's shapes like the PSP's graphics chip. tools/build_shaders.py turns this into port/shaders/game_shaders.h.
cbuffer Place : register(b0, space1)
{
    // From points of the PSP's screen to the range from -1 to 1
    float2 g_Scale;
    float2 g_Unused;
};

cbuffer Shade : register(b0, space3)
{
    float2 g_Texel;
    float g_HasTexture;
    float g_Function;
    float g_UsesAlpha;
    float g_IsDoubled;
    float g_HasFog;
    float g_AlphaTest;
    float g_AlphaValue;
    float g_AlphaMask;
    float g_IsStored;
    float g_ShadeUnused;
    float4 g_FogColor;
    float4 g_Environment;
};

Texture2D g_Texture : register(t0, space2);
SamplerState g_Sampler : register(s0, space2);

struct Input
{
    float3 position : TEXCOORD0;
    float3 uvq : TEXCOORD1;
    float fog : TEXCOORD2;
    float4 color : TEXCOORD3;
    float4 specular : TEXCOORD4;
};

struct Middle
{
    noperspective float4 color : TEXCOORD0;
    noperspective float4 uvqFog : TEXCOORD1;
    noperspective float3 specular : TEXCOORD2;
    float4 position : SV_Position;
};

Middle MainVertex(Input input)
{
    Middle output;
    output.position = float4(input.position.x * g_Scale.x - 1, 1 - input.position.y * g_Scale.y, input.position.z, 1);
    output.color = input.color * 255;
    output.uvqFog = float4(input.uvq, input.fog);
    output.specular = input.specular.rgb * 255;
    return output;
}

// Colours are counted from 0 to 255 and cut to whole numbers, like on the chip.
float4 ApplyTexture(float4 color, float4 texel)
{
    float3 mixed;
    if (g_Function == 0)
        mixed = floor((color.rgb + 1) * texel.rgb / 256);
    else if (g_Function == 1)
        mixed = g_UsesAlpha != 0 ? floor((color.rgb * (255 - texel.a) + texel.rgb * texel.a) / 255) : texel.rgb;
    else if (g_Function == 2)
        mixed = floor((color.rgb * (255 - texel.rgb) + g_Environment.rgb * texel.rgb) / 255);
    else if (g_Function == 3)
        mixed = texel.rgb;
    else
        mixed = min(color.rgb + texel.rgb, 255);
    if (g_IsDoubled != 0)
        mixed = min(mixed * 2, 255);
    if (g_UsesAlpha != 0) {
        if (g_Function == 3)
            color.a = texel.a;
        else if (g_Function != 1)
            color.a = floor((color.a + 1) * texel.a / 256);
    }
    return float4(mixed, color.a);
}

bool PassesAlpha(float alpha)
{
    int value = int(alpha + 0.5) & int(g_AlphaMask);
    int reference = int(g_AlphaValue);
    switch (int(g_AlphaTest)) {
    case 0:
        return false;
    case 2:
        return value == reference;
    case 3:
        return value != reference;
    case 4:
        return value < reference;
    case 5:
        return value <= reference;
    case 6:
        return value > reference;
    case 7:
        return value >= reference;
    default:
        return true;
    }
}

float4 MainPixel(Middle input) : SV_Target0
{
    float4 color = floor(input.color + 0.5);
    if (g_HasTexture != 0) {
        float2 place = input.uvqFog.xy / input.uvqFog.z * g_Texel;
        float4 texel = g_Texture.SampleLevel(g_Sampler, place, 0) * 255;
        // The PSP cuts colours to 5 bits, which on average takes 4 of 255. Effects that copy the picture again and again need that.
        if (g_IsStored != 0)
            texel.rgb = saturate((texel.rgb - 4) / 248) * 255;
        color = ApplyTexture(color, floor(texel + 0.5));
    }
    color.rgb = min(color.rgb + floor(input.specular + 0.5), 255);
    if (g_HasFog != 0) {
        float fog = floor(input.uvqFog.w * 255);
        color.rgb = floor((color.rgb * fog + g_FogColor.rgb * (255 - fog)) / 255);
    }
    if (!PassesAlpha(color.a))
        discard;
    return color / 255;
}
