/* @unit 0C1654EC-0C165554 +r32 */
/* From FrescoFlacko/power-stone cdc9f53, src/lib/adx/kb_cfg_ini.c, cut to the functions that are the same here. Credit: FrescoFlacko. See ORIGIN.md. */
extern int kbCfgIni_sub(void);
extern int syBtFlRead(int offset, unsigned char *destination, int size);
extern int syCacheOCWB(unsigned char *source, int size);

int kbCfgIni(void)
{
    int status;
    unsigned char reply[2];
    unsigned char *id;

    status = kbCfgIni_sub();
    id = reply;
    if (syBtFlRead(0x1a05e, id, 2) == 0) {
        if (id[0] != 255 || id[1] != 255) {
            unsigned char *saved_id = (unsigned char *)0x8c000070;
            *saved_id++ = id[0];
            *saved_id = id[1];
            syCacheOCWB((unsigned char *)0x8c000070, 2);
        }
    }
    return status;
}
