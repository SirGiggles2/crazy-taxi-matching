/* The Hitachi shc intrinsics the European decomp's C uses (_builtin_*), for sh-elf-gcc -m4-single-only -ml.
   Each one is the single SH-4 instruction (or instruction sequence) shc emits for it. Written for usproof.py;
   the decomp's own declarations (`extern float _builtin_sqrtf(float);`) follow these static definitions, which C
   allows (an extern declaration after a static one keeps internal linkage). */
#define _builtin_fabsf usp_fabsf
#define _builtin_sqrtf usp_sqrtf
#define _builtin_fsrra usp_fsrra
#define _builtin_fipr usp_fipr
#define _builtin_ftrv usp_ftrv
#define _builtin_ld_ext usp_ld_ext
#define _builtin_st_ext usp_st_ext
#define _builtin_fsca usp_fsca
#define _builtin_get_imask usp_get_imask
#define _builtin_set_imask usp_set_imask
#define _builtin_get_cr usp_get_cr
#define _builtin_set_cr usp_set_cr
#define _builtin_get_fpscr usp_get_fpscr
#define _builtin_set_fpscr usp_set_fpscr
#define _builtin_get_vbr usp_get_vbr
#define _builtin_prefetch usp_prefetch
#define _builtin_tas usp_tas
#define _builtin_trapa(n) __asm__ volatile ("trapa #" #n)

static inline float usp_fabsf(float x) { __asm__ ("fabs %0" : "+f"(x)); return x; }
static inline float usp_sqrtf(float x) { __asm__ ("fsqrt %0" : "+f"(x)); return x; }
static inline float usp_fsrra(float x) { __asm__ ("fsrra %0" : "+f"(x)); return x; }

static inline float usp_fipr(float *a, float *b)
{
    register float a0 __asm__("fr0") = a[0], a1 __asm__("fr1") = a[1], a2 __asm__("fr2") = a[2], a3 __asm__("fr3") = a[3];
    register float b0 __asm__("fr4") = b[0], b1 __asm__("fr5") = b[1], b2 __asm__("fr6") = b[2], b3 __asm__("fr7") = b[3];
    __asm__ ("fipr fv0,fv4" : "+f"(b3) : "f"(a0), "f"(a1), "f"(a2), "f"(a3), "f"(b0), "f"(b1), "f"(b2));
    return b3;
}

static inline void usp_ftrv(float *in, float *out)
{
    register float v0 __asm__("fr4") = in[0], v1 __asm__("fr5") = in[1], v2 __asm__("fr6") = in[2], v3 __asm__("fr7") = in[3];
    __asm__ volatile ("ftrv xmtrx,fv4" : "+f"(v0), "+f"(v1), "+f"(v2), "+f"(v3));
    out[0] = v0; out[1] = v1; out[2] = v2; out[3] = v3;
}

static inline void usp_ld_ext(float (*m)[4])
{
    float *p = &m[0][0];
    __asm__ volatile ("frchg\n\t"
                      "fmov.s @%0+,fr0\n\tfmov.s @%0+,fr1\n\tfmov.s @%0+,fr2\n\tfmov.s @%0+,fr3\n\t"
                      "fmov.s @%0+,fr4\n\tfmov.s @%0+,fr5\n\tfmov.s @%0+,fr6\n\tfmov.s @%0+,fr7\n\t"
                      "fmov.s @%0+,fr8\n\tfmov.s @%0+,fr9\n\tfmov.s @%0+,fr10\n\tfmov.s @%0+,fr11\n\t"
                      "fmov.s @%0+,fr12\n\tfmov.s @%0+,fr13\n\tfmov.s @%0+,fr14\n\tfmov.s @%0+,fr15\n\t"
                      "frchg" : "+r"(p) : : "memory");
}

static inline void usp_st_ext(float (*m)[4])
{
    float *p = &m[0][0] + 16;
    __asm__ volatile ("frchg\n\t"
                      "fmov.s fr15,@-%0\n\tfmov.s fr14,@-%0\n\tfmov.s fr13,@-%0\n\tfmov.s fr12,@-%0\n\t"
                      "fmov.s fr11,@-%0\n\tfmov.s fr10,@-%0\n\tfmov.s fr9,@-%0\n\tfmov.s fr8,@-%0\n\t"
                      "fmov.s fr7,@-%0\n\tfmov.s fr6,@-%0\n\tfmov.s fr5,@-%0\n\tfmov.s fr4,@-%0\n\t"
                      "fmov.s fr3,@-%0\n\tfmov.s fr2,@-%0\n\tfmov.s fr1,@-%0\n\tfmov.s fr0,@-%0\n\t"
                      "frchg" : "+r"(p) : : "memory");
}

static inline void usp_fsca(int a, float *s, float *c)
{
    register float fs __asm__("fr0");
    register float fc __asm__("fr1");
    __asm__ ("lds %2,fpul\n\tfsca fpul,dr0" : "=f"(fs), "=f"(fc) : "r"(a));
    *s = fs; *c = fc;
}

static inline int usp_get_imask(void) { int sr; __asm__ volatile ("stc sr,%0" : "=r"(sr)); return (sr >> 4) & 15; }
static inline void usp_set_imask(int m)
{
    int sr;
    __asm__ volatile ("stc sr,%0" : "=r"(sr));
    sr = (sr & ~0xF0) | ((m & 15) << 4);
    __asm__ volatile ("ldc %0,sr" : : "r"(sr));
}
static inline int usp_get_cr(void) { int sr; __asm__ volatile ("stc sr,%0" : "=r"(sr)); return sr; }
static inline void usp_set_cr(int sr) { __asm__ volatile ("ldc %0,sr" : : "r"(sr)); }
static inline int usp_get_fpscr(void) { int f; __asm__ volatile ("sts fpscr,%0" : "=r"(f)); return f; }
static inline void usp_set_fpscr(int f) { __asm__ volatile ("lds %0,fpscr" : : "r"(f)); }
static inline void *usp_get_vbr(void) { void *v; __asm__ volatile ("stc vbr,%0" : "=r"(v)); return v; }
static inline void usp_prefetch(void *p) { __asm__ volatile ("pref @%0" : : "r"(p)); }
static inline int usp_tas(char *p)
{
    int t;
    __asm__ volatile ("tas.b @%1\n\tmovt %0" : "=r"(t) : "r"(p) : "memory", "t");
    return t;
}

/* shc's remainder (ct2-us/runtime/shc_div.S, 2026-11-29): GCC's a % b is a - (a / b) * b through ___sdivsi3_i4i, so
   a % 0 = a; shc's _modls / _modlu (US 0C080348 / 0C080410) give 0 for b == 0 and store 0x44E at 0C2CD2F8. The C of a
   function whose remainder can see a zero divisor names these instead of %: they call shc_div.S's instruction-for-
   instruction copies of _modls / _modlu (probed equal on 5,806 pairs each, 377 with divisor 0). */
extern int __shc_modls(int, int);
extern unsigned int __shc_modlu(unsigned int, unsigned int);
#define usp_mods(a, b) __shc_modls((int)(a), (int)(b))
#define usp_modu(a, b) __shc_modlu((unsigned int)(a), (unsigned int)(b))