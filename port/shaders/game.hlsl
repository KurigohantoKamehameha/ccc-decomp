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
    float g_IsAlphaDoubled;
    float g_Blend;
    // The exponent for the brightness of a finished picture, or 0
    float g_Gamma;
    // Whether an enlarged picture gets sharp edges
    float g_Sharpens;
    float g_Unused2;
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

// All have a distance of 1, so everything runs straight over the screen.
struct Middle
{
    float4 color : TEXCOORD0;
    float4 uvqFog : TEXCOORD1;
    float3 specular : TEXCOORD2;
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

// Written with if, because the oldest OpenGL has neither switch nor whole numbers with bits. The game's masks are 0 or 255.
bool PassesAlpha(float alpha)
{
    float value = g_AlphaMask != 0 ? alpha : 0;
    if (g_AlphaTest == 1)
        return true;
    if (g_AlphaTest == 6)
        return value > g_AlphaValue;
    if (g_AlphaTest == 7)
        return value >= g_AlphaValue;
    if (g_AlphaTest == 5)
        return value <= g_AlphaValue;
    if (g_AlphaTest == 4)
        return value < g_AlphaValue;
    if (g_AlphaTest == 3)
        return value != g_AlphaValue;
    return g_AlphaTest == 2 && value == g_AlphaValue;
}

// Multiplies with the alpha where the blending asks for it. Cutting a colour to 5 bits and widening it again makes (c - 4) / 248 of
// c / 255 on average; without that, pictures of many faint layers get a haze.
float4 Finish(float4 color)
{
    float3 light = color.rgb * color.a / 255;
    bool isStored = g_IsStored != 0;
    if (g_Blend == 0)
        return isStored ? float4((color.rgb - 4) / 248, color.a / 255) : color / 255;
    if (g_Blend == 1) {
        float hidden = color.a / 255;
        if (!isStored)
            return float4(light / 255, hidden);
        // What black cannot lose any more is taken from the picture below.
        float3 left = max(4 - light, 0) / 248;
        return float4(max(light - 4, 0) / 248, 1 - (1 - hidden) * 255 / 248 + 2 * min(left.r, min(left.g, left.b)));
    }
    // The part of the loss that depends on the picture below is not known here, so these take the usual one.
    if (g_Blend == 2)
        return float4((isStored ? max(light - 2.5, 0) : light) / 255, color.a / 255);
    if (g_Blend == 3)
        return float4((isStored ? light + 2.5 : light) / 255, color.a / 255);
    return color / 255;
}

float4 ReadPoint(float2 at)
{
    float4 color = g_Texture.Sample(g_Sampler, (at + 0.5) * g_Texel);
    return float4(color.rgb * color.a, color.a);
}

float GetLight(float4 color)
{
    return color.r + 2 * color.g + color.b + 2 * color.a;
}

// Makes a picture larger than it is. Lines and outlines keep their direction and get narrow edges. The four points around give the
// range of the colours, so nothing glows around an edge. piece says where in its part of the picture the place is, from 0 to 1, and
// how large that part is: what lies beside it belongs to something else.
float4 ReadSharp(float2 place, float2 piece, float packedSize)
{
    float2 size;
    size.y = floor((packedSize + 0.5) / 1024);
    size.x = floor(packedSize - size.y * 1024 + 0.5);
    float2 at = place / g_Texel;
    float2 first = floor(at - piece * size + 0.5);
    float2 last = first + max(size - 1, 0);
    at -= 0.5;
    float2 corner = floor(at);
    float2 part = at - corner;
    float4 points[16];
    float light[16];
    int i;
    [unroll] for (i = 0; i < 16; i++) {
        points[i] = ReadPoint(clamp(corner + float2(i % 4 - 1, i / 4 - 1), first, last));
    }
    // Large pictures lie in memory as many small ones, so the points beyond the border are guessed: the shades go on as they were.
    [unroll] for (i = 0; i < 4; i++) {
        if (corner.x < first.x)
            points[i * 4 + 1] = points[i * 4] = 2 * points[i * 4 + 2] - points[i * 4 + 3];
        else if (corner.x == first.x)
            points[i * 4] = 2 * points[i * 4 + 1] - points[i * 4 + 2];
        if (corner.x >= last.x)
            points[i * 4 + 2] = points[i * 4 + 3] = 2 * points[i * 4 + 1] - points[i * 4];
        else if (corner.x == last.x - 1)
            points[i * 4 + 3] = 2 * points[i * 4 + 2] - points[i * 4 + 1];
    }
    [unroll] for (i = 0; i < 4; i++) {
        if (corner.y < first.y)
            points[i + 4] = points[i] = 2 * points[i + 8] - points[i + 12];
        else if (corner.y == first.y)
            points[i] = 2 * points[i + 4] - points[i + 8];
        if (corner.y >= last.y)
            points[i + 8] = points[i + 12] = 2 * points[i + 4] - points[i];
        else if (corner.y == last.y - 1)
            points[i + 12] = 2 * points[i + 8] - points[i + 4];
    }
    [unroll] for (i = 0; i < 16; i++) {
        points[i] = saturate(points[i]);
        light[i] = GetLight(points[i]);
    }
    // The direction in which the light changes. Looking between the points finds lines that are only one point wide.
    float3 change = 0;
    [unroll] for (i = 0; i < 9; i++) {
        int x = i % 3, y = i / 3, k = y * 4 + x;
        float2 near = max(1.5 - abs(float2(x, y) - 0.5 - part), 0);
        float right = light[k + 1] + light[k + 5] - light[k] - light[k + 4];
        float down = light[k + 4] + light[k + 5] - light[k] - light[k + 1];
        change += near.x * near.y * float3(right * right, down * down, right * down);
    }
    float2 turn = float2(change.x - change.y, 2 * change.z);
    float strength = length(turn);
    // 1 for a straight edge, 0 for a corner or a crossing
    float clear = strength / (change.x + change.y + 0.0001);
    clear = clear * clear;
    // Half the angle, from whichever of the two ways does not end in 0
    float2 across = turn.x >= 0 ? float2(strength + turn.x + 0.0001, turn.y) : float2(turn.y, strength - turn.x);
    across = normalize(across);
    float2 stretch = float2(1 - 0.4 * clear, 1 + 0.3 * clear);
    // Near points count most, and along an edge the reach is longer than across it.
    float4 sum = 0;
    float total = 0;
    [unroll] for (i = 0; i < 16; i++) {
        float2 way = float2(i % 4 - 1, i / 4 - 1) - part;
        float2 turned = float2(dot(way, float2(-across.y, across.x)), dot(way, across)) * stretch;
        float distance = min(dot(turned, turned) * 0.25, 1);
        float weight = (1 - distance) * (1 - distance) * (1 - 2.2 * distance);
        sum += points[i] * weight;
        total += weight;
    }
    float4 low = min(min(points[5], points[6]), min(points[9], points[10]));
    float4 high = max(max(points[5], points[6]), max(points[9], points[10]));
    float4 color = clamp(sum / total, low, high);
    return color.a > 0 ? saturate(float4(color.rgb / color.a, color.a)) : 0;
}

float4 MainPixel(Middle input) : SV_Target0
{
    float4 color = floor(input.color + 0.5);
    if (g_HasTexture != 0) {
        float2 place = input.uvqFog.xy / input.uvqFog.z * g_Texel;
        float4 texel = g_Sharpens != 0 ? ReadSharp(place, input.specular.xy / 255, input.uvqFog.w) : g_Texture.Sample(g_Sampler, place);
        color = ApplyTexture(color, floor(texel * 255 + 0.5));
    }
    if (g_Sharpens == 0)
        color.rgb = min(color.rgb + floor(input.specular + 0.5), 255);
    if (g_HasFog != 0) {
        float fog = floor(input.uvqFog.w * 255);
        color.rgb = floor((color.rgb * fog + g_FogColor.rgb * (255 - fog)) / 255);
    }
    if (!PassesAlpha(color.a))
        discard;
    if (g_IsAlphaDoubled != 0)
        color.a = min(color.a * 2, 255);
    if (g_Gamma != 0)
        color.rgb = pow(color.rgb / 255, g_Gamma) * 255;
    return saturate(Finish(color));
}
