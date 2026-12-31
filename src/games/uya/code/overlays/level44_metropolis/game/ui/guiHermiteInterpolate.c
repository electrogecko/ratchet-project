// shelf-compile-profile: g8_opt_stack_ps2eeas

extern void func_118E98(const char *, int, const char *);
extern const char D_2458A0[], D_2458B8[];

float guiHermiteInterpolate_Metropolis(float t, float start, float tangent0, float tangent1, float end)
{
    float t2, t3, value;

    if (!(t >= 0.0f && t <= 1.0f))
        func_118E98(D_2458A0, 36, D_2458B8);

    t2 = t * t;
    t3 = t2 * t;

    /* Keep the constant term outside the product to preserve rounding. */
    value = (2.0f * t3 - 3.0f * t2) * start;
    value += start;
    start = value;
    tangent0 = (t3 - 2.0f * t2 + t) * tangent0;
    tangent1 = (t3 - t2) * tangent1;
    end = (-(2.0f * t3) + 3.0f * t2) * end;

    return start + tangent0 + tangent1 + end;
}
