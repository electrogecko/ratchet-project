// shelf-compile-profile: g8_opt_stack_ps2eeas

int polylineTestCrossesScanline_Metropolis(const float *point, const float vertices[][4], int count)
{
    int i, next = 0, inside = 0;

    for (i = 0; i < count; ++i) {
        ++next;
        if (next == count)
            next = 0;

        /* Count a shared vertex only once by including just the upper endpoint. */
        if ((vertices[i][1] < point[1] && point[1] <= vertices[next][1]) ||
            (vertices[next][1] < point[1] && point[1] <= vertices[i][1])) {
            float x = vertices[i][0] + (point[1] - vertices[i][1]) /
                (vertices[next][1] - vertices[i][1]) * (vertices[next][0] - vertices[i][0]);
            if (x < point[0])
                inside = !inside;
        }
    }
    return inside;
}
