int Battle_GetDistanceBand(float value)
{
    float low = value - 0.3f;
    if (low <= 2.0f || value <= 2.0f)
        return 0;
    return (low <= 4.0f || value + 0.3f <= 4.0f) ? 1 : 2;
}
