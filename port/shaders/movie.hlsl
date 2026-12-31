// Redraws a movie with twice the points, with two small networks of the Anime4K project. Every step of them is one drawing of
// this shader. tools/build_shaders.py turns it into port/shaders/movie_shaders.h.
cbuffer Layer : register(b0, space3)
{
    // What to do, one divided by the size of the first texture, and whether the second one is added
    float4 g_Task;
    // The size of the picture, and one divided by the size of the second texture
    float4 g_Size;
    float4 g_Bias;
    // For each of the 9 places around a point: four rows for values above 0 and four for those below
    float4 g_Weights[72];
};

Texture2D g_Values : register(t0, space2);
SamplerState g_ValueSampler : register(s0, space2);
Texture2D g_Picture : register(t1, space2);
SamplerState g_PictureSampler : register(s1, space2);

float4 ReadValues(float2 place)
{
    place = clamp(place, 0, g_Size.xy - 1);
    return g_Values.Sample(g_ValueSampler, (place + 0.5) * g_Task.yz);
}

float4 ReadPicture(float2 place)
{
    place = clamp(place, 0, g_Size.xy - 1);
    return g_Picture.Sample(g_PictureSampler, (place + 0.5) * g_Size.zw);
}

// One triangle over the whole picture
float4 MainVertex(uint number : SV_VertexID) : SV_Position
{
    return float4(number == 1 ? 3 : -1, number == 2 ? 3 : -1, 0, 1);
}

float4 RunLayer(float2 place)
{
    float4 sum = g_Bias;
    [unroll] for (int i = 0; i < 9; i++) {
        float4 value = ReadValues(place + float2(i % 3 - 1, i / 3 - 1));
        float4 high = max(value, 0);
        float4 low = max(-value, 0);
        sum += g_Weights[i * 8] * high.x + g_Weights[i * 8 + 1] * high.y + g_Weights[i * 8 + 2] * high.z + g_Weights[i * 8 + 3] * high.w;
        sum += g_Weights[i * 8 + 4] * low.x + g_Weights[i * 8 + 5] * low.y + g_Weights[i * 8 + 6] * low.z + g_Weights[i * 8 + 7] * low.w;
    }
    if (g_Task.w != 0)
        sum += ReadPicture(place);
    return sum;
}

// The four values of the last layer are the changes of brightness in the four quarters of a point.
float4 Enlarge(float2 place)
{
    float2 source = floor(place / 2);
    float2 quarter = place - source * 2;
    float4 values = ReadValues(source);
    float2 row = quarter.y > 0 ? values.zw : values.xy;
    float2 from = (place - 0.5) / 2;
    float2 first = floor(from);
    float2 part = from - first;
    float4 high = lerp(ReadPicture(first), ReadPicture(first + float2(1, 0)), part.x);
    float4 low = lerp(ReadPicture(first + float2(0, 1)), ReadPicture(first + 1), part.x);
    return float4(saturate(lerp(high, low, part.y).rgb + (quarter.x > 0 ? row.y : row.x)), 1);
}

float4 MainPixel(float4 position : SV_Position) : SV_Target0
{
    float2 place = floor(position.xy);
    return g_Task.x != 0 ? Enlarge(place) : RunLayer(place);
}
