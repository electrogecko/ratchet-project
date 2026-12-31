/* Shared body of both projected-quad passes. Keep a single stack frame
 * and select the inset jitter gate and GS TEST value in each caller. */
    Quad quad __attribute__((aligned(16)));
    float matrix[4][4] __attribute__((aligned(16)));
    float offset[4] __attribute__((aligned(16)));
    float rotation[3][4] __attribute__((aligned(16)));
    int i, k, l;

    vaSetupEffectTex_Metropolis((unsigned char *)&quad, texture, 1, 128);
    quad.blend = 0x800000004aUL;
    quad.color[0] = quad.color[1] = quad.color[2] = quad.color[3] = 0x80808080;
    *(UyaQuadword *)matrix[3] = *(UyaQuadword *)position;
    quad.uv[0][0] = 0.0f;
    quad.uv[0][1] = 0.0f;
    quad.uv[1][0] = 0.0f;
    quad.uv[1][1] = 1.0f;
    quad.uv[2][0] = 1.0f;
    quad.uv[2][1] = 0.0f;
    quad.uv[3][0] = 1.0f;
    quad.uv[3][1] = 1.0f;
    {
        register UyaQuadword eye __asm__("vf1");
        register UyaQuadword base __asm__("vf2");
        __asm__ ("lqc2 %0,%2\n\tlqc2 %1,%3" : "=j"(base), "=j"(eye)
                 : "m"(*(UyaQuadword *)matrix[3]), "m"(*(UyaQuadword *)D_0024A040[D_00241298]) : "memory");
        __asm__ ("vsub.xyz %0,%0,%1" : "+j"(eye) : "j"(base));
        storeVector(matrix[0], eye);
    }
    vecNormalizeToLength_Metropolis(matrix[0], matrix[0], 1.0f);
    {
        float *view = D_0024A040[D_00241298];
        /* Keep the view stride separate from the axis displacement. */
        __asm__ ("" : "+r"(view));
        vecCross_Metropolis(matrix[1], matrix[0], view + 116);
    }
    vecNormalizeToLength_Metropolis(matrix[1], matrix[1], 1.0f);
    vecCross_Metropolis(matrix[2], matrix[1], matrix[0]);

    if (angle != 0.0f) {
        *(UyaQuadword *)offset = 0;
        offset[0] = angle;
        matrixFromEuler3x3_Metropolis(rotation, offset);
        matrixMultiply3x3_Metropolis(matrix, matrix, rotation);
    }
    vecScale_Metropolis(offset, matrix[0], distance);
    storeLoadedSumXYZ(matrix[3], matrix[3], offset);

    for (i = 0; i < 4; i++) {
        vecScale_Metropolis(quad.pos[i], D_002433F0[i], size);
        vecTransformByMatrix4_Metropolis(quad.pos[i], quad.pos[i], matrix);
    }
    vaVU0_addGSRegister_Metropolis(71, 0x31001);
    vaFastDrawQuadReal_Metropolis(&quad, 0, 0);

    /* Reuse the rotation rows for the centroid and the inset sample.
     * Only the projection changes. The second draw uses the original corners. */
    if (inset) {
        *(UyaQuadword *)rotation[0] = *(UyaQuadword *)quad.pos[0];
        {
            int j;
            for (j = 1; j < 4; j++)
                storeLoadedSumXYZ(rotation[0], rotation[0], quad.pos[j]);
        }
        vecScale_Metropolis(rotation[0], rotation[0], 0.25f);
        for (k = 0; k < 4; k++) {
            {
                register UyaQuadword origin __asm__("vf2") = loadVector(rotation[0]);
                register UyaQuadword delta __asm__("vf1") = loadVector(quad.pos[k]);
                __asm__ ("vsub.xyz %0,%0,%1" : "+j"(delta) : "j"(origin));
                storeVector(rotation[1], delta);
            }
            vecScale_Metropolis(rotation[1], rotation[1], 0.8f);
            {
                register UyaQuadword origin __asm__("vf2");
                register UyaQuadword delta __asm__("vf1");
                __asm__ ("lqc2 %0,%2\n\tlqc2 %1,%3\n\tvadd.xyz %0,%0,%1" : "=j"(origin), "=j"(delta)
                         : "m"(*(UyaQuadword *)rotation[0]), "m"(*(UyaQuadword *)rotation[1]));
                *(UyaQuadword *)rotation[1] = origin;
            }
            renderProjectEffectPointToScreen_Metropolis(rotation[1], &quad.uv[k][0], &quad.uv[k][1]);
#if REQUIRE_POSITIVE_INSET_JITTER
            if (jitter > 0.0f && !randomIntMod_Metropolis(1)) {
#else
            if (!randomIntMod_Metropolis(1)) {
#endif
                quad.uv[k][0] += randomFloatRange_Metropolis(-jitter, jitter);
                quad.uv[k][1] += randomFloatRange_Metropolis(-jitter, jitter);
            }
            if (quad.uv[k][0] > 1.0f)
                quad.uv[k][0] = 1.0f;
            else if (quad.uv[k][0] < 0.0f)
                quad.uv[k][0] = 0.0f;
            if (quad.uv[k][1] > 1.0f)
                quad.uv[k][1] = 1.0f;
            else if (quad.uv[k][1] < 0.0f)
                quad.uv[k][1] = 0.0f;
        }
    } else {
        for (l = 0; l < 4; l++) {
            renderProjectEffectPointToScreen_Metropolis(quad.pos[l], &quad.uv[l][0], &quad.uv[l][1]);
            if (!randomIntMod_Metropolis(1)) {
                quad.uv[l][0] += randomFloatRange_Metropolis(-jitter, jitter);
                quad.uv[l][1] += randomFloatRange_Metropolis(-jitter, jitter);
            }
            if (quad.uv[l][0] > 1.0f)
                quad.uv[l][0] = 1.0f;
            else if (quad.uv[l][0] < 0.0f)
                quad.uv[l][0] = 0.0f;
            if (quad.uv[l][1] > 1.0f)
                quad.uv[l][1] = 1.0f;
            else if (quad.uv[l][1] < 0.0f)
                quad.uv[l][1] = 0.0f;
        }
    }

    vaSetupEffectTex_Metropolis((unsigned char *)&quad, -1, 1, 128);
    quad.blend = 0x8000000054UL;
    vaVU0_addGSRegister_Metropolis(71, PROJECTED_QUAD_TEST);
    vaFastDrawQuadReal_Metropolis(&quad, 0, 0);
    vaVU0_addGSRegister_Metropolis(71, 0x5360b);
