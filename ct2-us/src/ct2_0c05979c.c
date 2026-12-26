/* @unit 0C05979C-0C05A0B0 +res00 */
/* Crazy Taxi 2 US 0C05979C-0C05A0B0 */
/* Worked out from the equivalent C in https://github.com/MemoryCard8MB/crazy-taxi-2-decomp and Sega's listing. */

/* Fog: tables per course, blending between them, areas with their own fog. */

typedef struct { float x, y, z; } VEC;

struct fog_pt { float x, y, d; };

struct fog {
    struct fog_pt *pt;
    int num;
    float density;
    unsigned int color;
    float *tbl;
};

struct fog_area { int no; float x, z, r, width; };

struct fog_work {
    float tbl[129];
    float density;
    unsigned int color;
};

extern int D_0c1ea81c;
extern int D_0c173d84, D_0c2abfb8;
extern VEC D_0c175e38;
extern struct fog D_0c130840[7], D_0c130bc8[13], D_0c130ec0[8];
extern struct fog_area D_0c1308cc[4], D_0c130ccc[4];
extern int D_0c130f60;
extern float D_0c2b4c18[14][129];
extern float D_0c2b6850, D_0c2b6854;
extern struct fog *D_0c2b6858;
extern int D_0c2b685c, D_0c2b6860;
extern struct fog_work D_0c2b6864;
extern int D_0c2b6a70;
extern struct fog_work D_0c2b6a74;
extern struct fog_work *D_0c2b6c80;

extern float _builtin_sqrtf(float);
extern void FUN_0c059c64(struct fog_pt *pt, int num, float *out, int n);
extern void FUN_0c0702f0(void);
void FUN_0c05946a(void);
void FUN_0c0595b2(void);
void FUN_0c059858(void);

void nlFogDensityF(float dens);
void thunk_kmSetFogTable_0c071a70(float *tbl);
void FUN_0c0719e0(unsigned int color);
void nlFogTableOff(void);
int FUN_0c05995e(void);

/* no fog */
void FUN_0c05909c(void)
{
    D_0c130f60 = 0;
    D_0c2b6c80 = 0;
}

/* set the fog up for the course */
void FUN_0c0590a8(void)
{
    int i, j, no, num;
    struct fog *tbl;

    switch (D_0c1ea81c) {
    case 0:
        tbl = D_0c130840;
        num = 7;
        if (D_0c173d84 == 1) {
            D_0c130f60 = 1;
            no = 1;
        } else {
            D_0c130f60 = 1;
            no = 0;
        }
        break;
    case 1:
        D_0c130f60 = 1;
        tbl = D_0c130bc8;
        if (D_0c173d84 == 1) no = 9;
        else no = 0;
        num = 13;
        break;
    case 2:
        tbl = D_0c130ec0;
        num = 8;
        D_0c2b6854 = 0.0f;
        switch (D_0c2abfb8) {
        case 6:
            D_0c130f60 = 1;
            no = 3;
            FUN_0c059c64(tbl[no].pt, tbl[no].num, &D_0c2b4c18[0][0], 128);
            tbl[no].tbl = &D_0c2b4c18[0][0];
            break;
        case 7:
            D_0c130f60 = 0;
            no = 7;
            FUN_0c059c64(tbl[no].pt, tbl[no].num, &D_0c2b4c18[0][0], 128);
            tbl[no].tbl = &D_0c2b4c18[0][0];
            break;
        case 11:
            D_0c130f60 = 1;
            no = 1;
            FUN_0c059c64(tbl[no].pt, tbl[no].num, &D_0c2b4c18[0][0], 128);
            tbl[no].tbl = &D_0c2b4c18[0][0];
            FUN_0c059c64(tbl[no + 4].pt, tbl[no + 4].num, D_0c2b4c18[0] + 129, 128);
            tbl[no + 4].tbl = D_0c2b4c18[0] + 129;
            break;
        case 12:
            D_0c130f60 = 1;
            no = 2;
            FUN_0c059c64(tbl[no].pt, tbl[no].num, &D_0c2b4c18[0][0], 128);
            tbl[no].tbl = &D_0c2b4c18[0][0];
            FUN_0c059c64(tbl[no + 4].pt, tbl[no + 4].num, D_0c2b4c18[0] + 129, 128);
            tbl[no + 4].tbl = D_0c2b4c18[0] + 129;
            break;
        default:
            D_0c130f60 = 0;
            no = 0;
            for (j = 0; j < 129; j++) (*D_0c2b4c18)[j] = 0.0f;
            tbl[no].tbl = &D_0c2b4c18[0][0];
        }
        break;
    default:
        D_0c130f60 = 0;
        tbl = D_0c130bc8;
        no = 0;
        num = 13;
        FUN_0c05995e();
        break;
    }
    if (D_0c1ea81c != 2) {
        for (i = 0; i < num; i++) {
            FUN_0c059c64(tbl[i].pt, tbl[i].num, D_0c2b4c18[i], 128);
            tbl[i].tbl = D_0c2b4c18[i];
        }
    }
    for (j = 0; j < 129; j++) D_0c2b6864.tbl[j] = tbl[no].tbl[j];
    D_0c2b6864.density = tbl[no].density;
    D_0c2b6864.color = tbl[no].color;
    D_0c2b685c = D_0c2b6a70 = no;
    D_0c2b6c80 = (struct fog_work *)&D_0c2b6a70;
}

void FUN_0c059298(void)
{
    int i, color, a, b;

    FUN_0c0702f0();
    switch (D_0c1ea81c) {
    case 0:
        FUN_0c05946a();
        break;
    case 1:
        FUN_0c0595b2();
        break;
    case 2:
        FUN_0c059858();
        break;
    }
    if (D_0c2b6854 > 0.0f) {
        for (i = 0; i < 129; i++) D_0c2b6864.tbl[i] += (D_0c2b6858->tbl[i] - D_0c2b6864.tbl[i]) * D_0c2b6850;
        color = 0;
        a = (D_0c2b6864.color & 0xff0000) >> 16;
        b = (D_0c2b6858->color & 0xff0000) >> 16;
        color += ((int)((float)(b - a) * D_0c2b6850) & 255) << 16;
        a = (D_0c2b6864.color & 0xff00) >> 8;
        b = (D_0c2b6858->color & 0xff00) >> 8;
        color += ((int)((float)(b - a) * D_0c2b6850) & 255) << 8;
        a = D_0c2b6864.color & 255;
        b = D_0c2b6858->color & 255;
        color += (int)((float)(b - a) * D_0c2b6850) & 255;
        D_0c2b6864.color += color;
        D_0c2b6864.density += (D_0c2b6858->density - D_0c2b6864.tbl[i]) * D_0c2b6850;
        D_0c2b6854--;
        D_0c2b6c80 = &D_0c2b6864;
    } else if (D_0c2b6a70 == 257) {
        D_0c2b6a70 = D_0c2b685c;
        for (i = 0; i < 129; i++) D_0c2b6864.tbl[i] = D_0c2b6858->tbl[i];
        D_0c2b6864.density = D_0c2b6858->density;
        D_0c2b6864.color = D_0c2b6858->color;
        D_0c2b6c80 = &D_0c2b6864;
    } else if ((D_0c2b6a70 == 0 && D_0c1ea81c == 1) || (D_0c2b6a70 == 0 && D_0c1ea81c == 0)) {
        D_0c2b6c80 = &D_0c2b6a74;
    } else {
        D_0c2b6c80 = &D_0c2b6864;
    }
}

void FUN_0c05946a(void)
{
    int i, no, n;
    struct fog *p;
    float dx, dz, r, dist, rate;

    no = -1;
    for (i = 0; i < 4; i++) {
        dx = D_0c1308cc[i].x - D_0c175e38.x;
        dz = D_0c1308cc[i].z - D_0c175e38.z;
        r = D_0c1308cc[i].r + D_0c1308cc[i].width;
        dist = dx * dx + dz * dz;
        if (dist < r * r) {
            no = i;
            break;
        }
    }
    if (no != -1) {
        if (D_0c1308cc[no].r * D_0c1308cc[no].r > dist) {
            n = D_0c1308cc[no].no;
            for (i = 0; i < 129; i++) D_0c2b6a74.tbl[i] = D_0c130840[n].tbl[i];
            D_0c2b6a74.color = D_0c130840[n].color;
            D_0c2b6a74.density = D_0c130840[n].density;
        } else {
            rate = -((_builtin_sqrtf(dist) - D_0c1308cc[no].r) / D_0c1308cc[no].width) + 1.0f;
            p = &D_0c130840[D_0c1308cc[no].no];
            for (i = 0; i < 129; i++) D_0c2b6a74.tbl[i] = p->tbl[i] * rate;
            D_0c2b6a74.color = p->color;
            D_0c2b6a74.density = p->density;
        }
    } else {
        for (i = 0; i < 129; i++) D_0c2b6a74.tbl[i] = 0.0f;
        D_0c2b6a74.color = 0;
        D_0c2b6a74.density = 40000.0f;
    }
    D_0c2b6860 = 0;
}

void FUN_0c0595b2(void)
{
    int i, no, n, color, a, b;
    struct fog *p0, *p1;
    float dx, dz, r, dist, rate;

    switch (D_0c2b6860) {
    case 1:
        if (D_0c2b685c != 1) {
            D_0c2b6854 = 60.0f;
            D_0c2b6850 = 0.2f;
            D_0c2b685c = 1;
        }
        break;
    case 0:
        if (D_0c2b685c != 0) {
            if (D_0c2b6a70 == 1) {
                D_0c2b6854 = 60.0f;
                D_0c2b6850 = 0.2f;
            } else {
                D_0c2b6854 = 0.0f;
            }
            D_0c2b685c = 0;
        }
        break;
    case 9:
        if (D_0c2b685c != 9) {
            if (D_0c2b6a70 == 1) {
                D_0c2b6854 = 60.0f;
                D_0c2b6850 = 0.2f;
            } else {
                D_0c2b6854 = 0.0f;
            }
            D_0c2b685c = 9;
        }
        break;
    case 2:
    case 3:
    case 10:
    case 11:
        if (D_0c2b685c != D_0c2b6860) {
            D_0c2b685c = D_0c2b6860;
            D_0c2b6854 = 0.0f;
        }
        break;
    default:
        D_0c2b685c = 0;
    }
    D_0c2b6860 = 0;
    if (D_0c2b685c != D_0c2b6a70) {
        D_0c2b6a70 = 257;
        D_0c2b6858 = &D_0c130bc8[D_0c2b685c];
    }
    if (D_0c2b685c == 0) {
        no = -1;
        for (i = 0; i < 4; i++) {
            dx = D_0c130ccc[i].x - D_0c175e38.x;
            dz = D_0c130ccc[i].z - D_0c175e38.z;
            r = D_0c130ccc[i].r + D_0c130ccc[i].width;
            dist = dx * dx + dz * dz;
            if (r * r > dist) {
                no = i;
                break;
            }
        }
        if (no != -1) {
            if (D_0c130ccc[no].r * D_0c130ccc[no].r > dist) {
                n = D_0c130ccc[no].no;
                for (i = 0; i < 129; i++) D_0c2b6a74.tbl[i] = D_0c130bc8[n].tbl[i];
                D_0c2b6a74.color = D_0c130bc8[n].color;
                D_0c2b6a74.density = D_0c130bc8[n].density;
            } else {
                rate = -((_builtin_sqrtf(dist) - D_0c130ccc[no].r) / D_0c130ccc[no].width) + 1.0f;
                p0 = &D_0c130bc8[0];
                p1 = &D_0c130bc8[D_0c130ccc[no].no];
                for (i = 0; i < 129; i++) D_0c2b6a74.tbl[i] = p0->tbl[i] + (p1->tbl[i] - p0->tbl[i]) * rate;
                color = 0;
                a = (p0->color & 0xff0000) >> 16;
                b = (p1->color & 0xff0000) >> 16;
                color += ((int)((float)a + (float)(b - a) * rate) & 255) << 16;
                a = (p0->color & 0xff00) >> 8;
                b = (p1->color & 0xff00) >> 8;
                color += ((int)((float)a + (float)(b - a) * rate) & 255) << 8;
                a = p0->color & 255;
                b = p1->color & 255;
                color += (int)((float)a + (float)(b - a) * rate) & 255;
                D_0c2b6a74.color = color;
                D_0c2b6a74.density = p0->density + (p1->density - p0->density) * rate;
            }
        } else {
            for (i = 0; i < 129; i++) D_0c2b6a74.tbl[i] = D_0c130bc8[0].tbl[i];
            D_0c2b6a74.color = D_0c130bc8[0].color;
            D_0c2b6a74.density = D_0c130bc8[0].density;
        }
    }
}

void FUN_0c059858(void)
{
    switch (D_0c2b6860) {
    case 4:
        if (D_0c2b685c != 4) {
            D_0c2b685c = 4;
            D_0c2b6854 = 0.0f;
        }
        break;
    case 5:
        if (D_0c2b685c != 5) {
            D_0c2b685c = 5;
            D_0c2b6854 = 0.0f;
        }
        break;
    case 6:
        if (D_0c2b685c != 6) {
            D_0c2b685c = 6;
            D_0c2b6854 = 0.0f;
        }
        break;
    case 7:
        if (D_0c2b685c != 7) {
            D_0c2b685c = 7;
            D_0c2b6854 = 0.0f;
        }
        break;
    case 1:
        if (D_0c2b685c == 4) {
            D_0c2b685c = 1;
            D_0c2b6854 = 0.0f;
        }
        break;
    case 2:
        if (D_0c2b685c == 4) {
            D_0c2b685c = 2;
            D_0c2b6854 = 0.0f;
        }
        break;
    }
    if (D_0c2b685c != D_0c2b6a70) {
        D_0c2b6a70 = 257;
        D_0c2b6858 = &D_0c130ec0[D_0c2b685c];
    }
}

void thunk_FUN_0c05995e(void)
{
    FUN_0c05995e();
}

/* ask for a fog setting */
void FUN_0c059908(int no)
{
    D_0c2b6860 = no;
}

/* give the fog to the hardware */
void FUN_0c05990e(void)
{
    if (D_0c130f60) {
        if (D_0c2b6c80) {
            nlFogDensityF(D_0c2b6c80->density);
            thunk_kmSetFogTable_0c071a70(D_0c2b6c80->tbl);
            FUN_0c0719e0(D_0c2b6c80->color);
        }
    } else {
        nlFogTableOff();
    }
}

int FUN_0c059954(void)
{
    D_0c130f60 = 1;
    return 1;
}

int FUN_0c05995e(void)
{
    D_0c130f60 = 0;
    return 1;
}

void US_0c05a068(void) {}
void US_0c05a06c(void) {}
void US_0c05a070(void) {}
void US_0c05a074(void) {}
void US_0c05a078(void) {}
