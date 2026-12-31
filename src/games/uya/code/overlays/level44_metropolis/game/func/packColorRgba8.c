// shelf-compile-profile: g8_ps2eeas

unsigned int packColorRgba8_Metropolis(float red, float green, float blue, float alpha)
{
    unsigned int g = ((unsigned int)(int)(green * 255.0f) & 0xFFu) << 8;
    unsigned int r = (unsigned int)(int)(red * 255.0f) & 0xFFu;
    unsigned int b = (unsigned int)(int)(blue * 255.0f) & 0xFFu;
    unsigned int a = (unsigned int)(int)(alpha * 255.0f);

    return r | g | (b << 16) | (a << 24);
}
