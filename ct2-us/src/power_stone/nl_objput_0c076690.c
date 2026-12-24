/* @unit 0C076690-0C07699C +r13 +res00 -align16 +abs=_g_ambience=0C2BDB2C,_g_ambience_default=0C1455A8,_g_eye_dir=0C1455D0,_g_fade_base=0C1455E0,_g_fade_offset=0C1455F0,_g_light_dir=0C1455B0,_g_model_matrix=0C2BDEA8,_g_model_view_matrix=0C2BDE68,_g_objput_build_date=0C117536,_g_objput_unknown=0C2BDF28,_g_saved_matrix=0C2C1F38,_g_specular_dir=0C1455C0,_g_specular_power=0C2BDF38,_g_trnsl_mode=0C2B9708,_nlMakeModelViewProjectMatrix_objput=0C076EC0 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/naomi/nl_objput.c, rewritten for the version used here. Credit: FrescoFlacko. See ORIGIN.md. */
/* nlObjPut family: draw a model with the world or the view matrix */
typedef struct { float x, y, z; } Vec3;
typedef struct { int w[3]; } Words3;

extern float g_ambience_default;
extern float g_ambience;
extern int g_objput_unknown;
extern float g_specular_power[32][128];
extern float g_saved_matrix[16];
extern float g_model_matrix[16];
extern float g_model_view_matrix[16];
extern float g_light_dir[4];
extern float g_specular_dir[3];
extern float g_eye_dir[3];
extern Vec3 g_fade_base;
extern Vec3 g_fade_offset;
extern int g_trnsl_mode;

void nlGetMatrix8(float *m);
void nlLoadMatrix8(float *m);
void nlMultiMatrixRevOrder8(float *m);
void nlInvLightVector(void);
void nlInvLightVectorUseViewMatrix(void);
void nlMakeModelViewProjectMatrix_objput(void);
void nlPushMatrix(float *m);
void nlobjput_sub(int *model);
void nlobjput_sub_trnsl(int *model, float alpha);

extern char g_objput_build_date[];

/* the build date that follows "NLOBJPUT Ver 0.99 ..." */
char *nl_objput_version(void)
{
    return g_objput_build_date;
}

void nlObjPutInit(void)
{
    int i, j, k;
    float y, p;

    g_ambience = g_ambience_default;
    g_objput_unknown = 0;
    for (i = 0; i < 32; i++) {
        for (j = 0; j < 128; j++) {
            p = 1.0f;
            g_specular_power[i][j] = 0.0f;
            if (0U)                         /* dead code, but it counts for the register order */
                y = 0.0f;
            y = (float)j * 0.292892992f / 127.0f + 0.707107008f;
            y *= y;
            y += y;
            y -= 1.0f;
            y *= y;
            if (i < 2) {
                g_specular_power[i][j] = y;
            } else {
                for (k = 0; k < i; k++)
                    p *= y;
                g_specular_power[i][j] = p;
            }
        }
    }
}

void nlObjPutWorldMatrixMode(void)
{
    float *saved = g_saved_matrix;

    nlGetMatrix8(saved);
    nlMultiMatrixRevOrder8(g_model_matrix);
    nlGetMatrix8(g_model_view_matrix);
    nlLoadMatrix8(saved);
}

/* model[1] holds the flags; bit 1: the model needs no light vector */
void nlObjPut(int *model)
{
    int flags = model[1];

    if (!(flags & 2))
        nlInvLightVector();
    nlPushMatrix(0);
    nlMultiMatrixRevOrder8(g_model_view_matrix);
    nlobjput_sub(model);
}

void nlObjPutUseViewMatrix(int *model)
{
    if (!(model[1] & 2))
        nlInvLightVectorUseViewMatrix();
    nlMakeModelViewProjectMatrix_objput();
    nlobjput_sub(model);
}

void nlObjPutTrnsl(int *model, float alpha)
{
    if (!(model[1] & 2))
        nlInvLightVector();
    nlPushMatrix(0);
    nlMultiMatrixRevOrder8(g_model_view_matrix);
    nlobjput_sub_trnsl(model, alpha);
}

void nlObjPutUseViewMatrixTrnsl(int *model, float alpha)
{
    if (!(model[1] & 2))
        nlInvLightVectorUseViewMatrix();
    nlMakeModelViewProjectMatrix_objput();
    nlobjput_sub_trnsl(model, alpha);
}

void FUN_0c076130(float value)
{
    g_ambience_default = value;
    g_ambience = value;
}

void nlObjPutSetSpecularEyeDirectionF(float x, float y, float z)
{
    g_specular_dir[0] = g_light_dir[0] + x;
    g_specular_dir[1] = g_light_dir[1] + y;
    g_specular_dir[2] = g_light_dir[2] + z;
    g_eye_dir[0] = x;
    g_eye_dir[1] = y;
    g_eye_dir[2] = z;
}

void FUN_0c076170(float *v)
{
    nlObjPutSetSpecularEyeDirectionF(v[0], v[1], v[2]);
}

void nlObjPutSetLightDirectionF(float x, float y, float z);

void nlObjPutSetLightDirectionV(float *v)
{
    nlObjPutSetLightDirectionF(v[0], v[1], v[2]);
}

void nlObjPutSetLightDirectionF(float x, float y, float z)
{
    g_light_dir[0] = x;
    g_light_dir[1] = y;
    g_light_dir[2] = z;
    g_light_dir[3] = z + 1.0f;
    g_specular_dir[0] = x;
    g_specular_dir[1] = y;
    g_specular_dir[2] = z + 1.0f;
    g_eye_dir[0] = 0.0f;
    g_eye_dir[1] = 0.0f;
    g_eye_dir[2] = 1.0f;
}

void FUN_0c076230(float r, float g, float b)
{
    g_fade_base.x = r;
    g_fade_base.y = g;
    g_fade_base.z = b;
    *(Words3 *)&g_fade_offset = *(Words3 *)&g_fade_base;
}

void FUN_0c076250(float r, float g, float b)
{
    g_fade_base.x = r;
    g_fade_base.y = g;
    g_fade_base.z = b;
}

void FUN_0c076260(float r, float g, float b)
{
    g_fade_offset.x = r;
    g_fade_offset.y = g;
    g_fade_offset.z = b;
}

void FUN_0c076270(int src, int dst)
{
    g_trnsl_mode = ((~src & 7) << 5) + ((~dst & 7) << 2);
}
