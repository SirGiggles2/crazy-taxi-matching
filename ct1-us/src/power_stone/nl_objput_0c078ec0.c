/* @unit 0C078EC0-0C0791CC +r32 -align16 +abs=_g_ambience=0C2B0604,_g_ambience_default=0C148640,_g_eye_dir=0C148668,_g_fade_base=0C148678,_g_fade_offset=0C148688,_g_light_dir=0C148648,_g_model_matrix=0C2B0988,_g_model_view_matrix=0C2B0948,_g_objput_build_date=0C0D9876,_g_objput_unknown=0C2B4A48,_g_saved_matrix=0C2B4A08,_g_specular_dir=0C148658,_g_specular_power=0C2B0A08,_g_trnsl_mode=0C148448 */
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
            y = (float)j * 0.292893052f / 127.0f + 0.707106948f;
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

void nlObjPutSetGlobalAmbience(float value)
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

void nlObjPutSetSpecularEyeDirectionV(float *v)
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

void nlObjPutSetFadeColor(float r, float g, float b)
{
    g_fade_base.x = r;
    g_fade_base.y = g;
    g_fade_base.z = b;
    *(Words3 *)&g_fade_offset = *(Words3 *)&g_fade_base;
}

void nlObjPutSetFadeColorBase(float r, float g, float b)
{
    g_fade_base.x = r;
    g_fade_base.y = g;
    g_fade_base.z = b;
}

void nlObjPutSetFadeColorOffset(float r, float g, float b)
{
    g_fade_offset.x = r;
    g_fade_offset.y = g;
    g_fade_offset.z = b;
}

void nlObjPutSetTrnslMode(int src, int dst)
{
    g_trnsl_mode = ((~src & 7) << 5) + ((~dst & 7) << 2);
}
