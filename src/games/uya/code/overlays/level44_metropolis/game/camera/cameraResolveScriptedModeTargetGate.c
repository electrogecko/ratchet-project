#include "metropolis_vector.h"

typedef float Vector[4] __attribute__((aligned(16)));
typedef struct {
    Vector forward;
    char pad[108];
    unsigned char mode;
    char gap[7];
    short id, type;
    char tail[12];
    int index;
} Camera;

typedef struct {
    char pad[64];
    Vector pos;
    char gap[8];
    float yaw;
    char tail[148];
    struct { char pad[192]; Vector forward; } *moby;
    int unused[2], type;
} Focus;

typedef struct {
    char pad[80];
    Camera *cam, *next;
    char gap[56];
    Vector up;
    char extra[176];
    Focus focus;
    char tail[528];
} View;

typedef struct {
    char pad[32];
    short frames[4], active[4], timer[4];
    char gap[4];
    unsigned char entered[4];
} Script;

extern struct { char pad[28]; Script *script; } *D_00247ED0;
extern struct {
    char pad[408];
    unsigned short count;
    unsigned int time, levels;
} D_00200420;
extern int D_001DC560[4], D_0024145C;
extern unsigned int D_00240508;
extern View D_0024A040[];
extern struct Volume { char pad[24]; int flags; } *cameraFindFocusVolumeAtPosition_Metropolis(float *, float);
extern float vaFastCosf_Metropolis(float);
extern float vaFastSinf_Metropolis(float);
extern void cameraRequestForwardProjection_Metropolis(int, float *, float, float);
extern float vecDot3_Metropolis(float *, float *);
extern void vecScale_Metropolis(float *, float *, float);
extern float vecLength_Metropolis(float *);
extern float vaFastArcSin_Metropolis(float);
extern void cameraResetPlayerToDefaultContext_Metropolis(int, int);
extern int vaFastDecTimeShort_Metropolis(short *);

int cameraResolveScriptedModeTargetGate_Metropolis(Camera *cam, Camera *from)
{
    View *v = &D_0024A040[cam->index];
    Focus *focus = &v->focus;
    Script *p = D_00247ED0[cam->id].script;
    Vector temp, forward, heading;

    if (D_001DC560[cam->index]) {
        D_001DC560[cam->index] = 0;
        return 0;
    }
    D_001DC560[cam->index] = 0;
    if (focus->type == cam->type || focus->type == 81) {
        Camera *current = v->cam;
        if ((from->type == 32 || from->type == 0 || from->type == 10 || from->type == 14 || from->type == 2) &&
            (from->type == 32 || current->type == 0 || current->type == 10 ||
             current->type == 14 || current->type == 2)) {
            struct Volume *volume;
            *(UyaQuadword *)temp = *(UyaQuadword *)focus->pos;
            volume = cameraFindFocusVolumeAtPosition_Metropolis(temp, 0.25f);
            if (volume && (volume->flags & 1))
                return 0;
            p->active[cam->index] = 1;
            p->timer[cam->index] = 0;
            p->frames[cam->index]++;
            if (p->frames[cam->index] > 6) {
                if ((v->next && v->next->type == 32) || current->type == 32) {
                    p->entered[cam->index] = 1;
                    return 1;
                }
                if (!current->type)
                    cam->mode = 5;
                return 1;
            }
            if ((v->next && v->next->type == 32) || current->type == 32) {
                p->entered[cam->index] = 1;
                return 1;
            }
            temp[0] = vaFastCosf_Metropolis(focus->yaw);
            temp[1] = vaFastSinf_Metropolis(focus->yaw);
            temp[2] = 0.f;
            cameraRequestForwardProjection_Metropolis(cam->index, temp, 0.06981317f, temp[2]);
        } else {
            p->frames[cam->index] = 0;
            p->active[cam->index] = 0;
        }
    } else {
        p->frames[cam->index] = 0;
        if (p->active[cam->index]) {
            p->active[cam->index] = 0;
            if (!v->cam->type) {
                float len, dot;
                if (D_00200420.count < 65535)
                    D_00200420.count++;
                {
                    unsigned int now = D_00240508;
                    if (D_00200420.time < now)
                        D_00200420.time = now;
                }
                D_00200420.levels |= 1 << D_0024145C;
                D_00200420.levels |= 0x80000000;

                /* Compare headings in the plane perpendicular to view up. */
                dot = vecDot3_Metropolis(v->up, v->cam->forward);
                vecScale_Metropolis(temp, v->up, dot);
                storeLoadedDifferenceXYZ(forward, v->cam->forward, temp);
                dot = vecDot3_Metropolis(v->up, focus->moby->forward);
                vecScale_Metropolis(temp, v->up, dot);
                storeLoadedDifferenceXYZ(heading, focus->moby->forward, temp);
                len = vecLength_Metropolis(heading);
                if (len != 0.f)
                    len *= vecLength_Metropolis(forward);
                if (len != 0.f && 1.5707964f - vaFastArcSin_Metropolis(
                        vecDot3_Metropolis(heading, forward) / len) >= 1.3962634f) {
                    cameraResetPlayerToDefaultContext_Metropolis(cam->index, 1);
                    return 0;
                }
                p->timer[cam->index] = 30;
            }
        }
    }

    if (p->timer[cam->index] && v->cam->type != 32 && (!v->next || v->next->type == 32)) {
        vaFastDecTimeShort_Metropolis(&p->timer[cam->index]);
        temp[0] = vaFastCosf_Metropolis(focus->yaw);
        temp[1] = vaFastSinf_Metropolis(focus->yaw);
        temp[2] = 0.f;
        cameraRequestForwardProjection_Metropolis(cam->index, temp, 0.13962634f, temp[2]);
    }
    return 0;
}
