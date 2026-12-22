/* @unit 0C010080-0C0100C4 +abs=_startup_dst_a=0C173504,_startup_src_a=0C0970C4,_startup_dst_b=0C173520,_startup_src_b=0C096C34,__quick_odd_mvn=0C080600,__quick_mvn=0C080544 */
typedef struct { int words[7]; } StartupWords7;
typedef struct { int words[292]; } StartupWords292;

extern StartupWords7 startup_dst_a;
extern const StartupWords7 startup_src_a;
extern StartupWords292 startup_dst_b;
extern const StartupWords292 startup_src_b;

void FUN_0c010080(void)
{
    startup_dst_a = startup_src_a;
}

void FUN_0c010092(void)
{
    startup_dst_b = startup_src_b;
}

void FUN_0c0100a6(void)
{
}
