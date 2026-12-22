/* @unit 0C149700-0C149CA8 +abs=_pdgEnableSupport=0C2CEF7C,_pdgKaedeInitFlag=0C2CEF80,_pdgGunMode=0C2CEF84,_pdgPeripheral=0C2CEF88,_pdgPerError=0C2CF468,_pdgLogic=0C2CF4C8,_pdgThOn=0C2CF4CC,_pdgThOff=0C2CF4CD,_pad_l_pressed=0C2CF4CE,_pad_r_pressed=0C2CF4E6,_pdgGunHandlerNo=0C16DFEC,_pdgAutoServer=0C16DFF0,_pad_no_device=0C16DFF4,_pad_gun_ports=0C16E000 */
/* Shinobi peripheral library pdmain.c (pd Ver 1.50, Jul 30 1999).
 * C shape adapted from reshaped's Sonic Adventure 2 decomp, sdk/shinobi/pdmain.c (pd Ver 1.51), with credit. */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef short Sint16;
typedef unsigned long Uint32;
typedef long Sint32;
typedef Sint32 Bool;
#define NULL ((void *)0)

typedef struct {
    Uint8 on;
    Uint8 old;
    Uint8 connect;
    Uint8 remove;
    Uint8 response;
    Uint8 dst_ap;
    Uint8 src_ap;
    Uint8 datasize;
    void *recvdata;
    Sint32 errcode;
    Uint32 reserved[2];
} KDS_DEVICE;

typedef struct {
    Uint32 function;
    Uint8 fd[3][4];
    Uint8 is_root;
    Uint8 area_code;
    Uint8 connector_dir[2];
    char product_name[32];
    char license[64];
    Uint16 stdby_pow;
    Uint16 max_pow;
} KDS_DEVICEINFO;

typedef struct {
    Uint32 button;
} KDS_CONTROLLERINFO;

typedef struct PDS_PERIPHERAL {
    Uint32 id;
    Uint32 support;
    Uint32 on;
    Uint32 off;
    Uint32 press;
    Uint32 release;
    Uint16 r, l;
    Sint16 x1, y1, x2, y2;
    char *name;
    void *extend;
    Uint32 old;
    void *info;
} PDS_PERIPHERAL;

void *memset(void *, int, Uint32);
Sint32 kdInitSystemEx(Sint32 *devmap, void **recvbuf, void *sendbuf, Sint32 num);
const KDS_DEVICEINFO *kdGetDeviceInfo(Sint32 device);
const KDS_DEVICE *kdGetDevice(Sint32 device);
Sint32 kdDevGetControllerInfo(KDS_CONTROLLERINFO *sinfo, const KDS_DEVICEINFO *info);
Sint32 kdSetDriverMode(Sint32 type, Sint32 mode);
Sint32 kdGetDriverMode(Sint32 type);
void kdExitSystem(void);
void kdSetHandler(Uint32 no, void (*handler)(void));
void kdGetGunPosition(Sint32 *x, Sint32 *y);
Sint32 kdGetGunLatchedPort(void);

extern const Uint32 pdgGunHandlerNo;
extern const Bool pdgAutoServer;
extern Bool pdgEnableSupport;
extern Bool pdgKaedeInitFlag;
extern Uint32 pdgGunMode;
extern PDS_PERIPHERAL pdgPeripheral[24];
extern Sint32 pdgPerError[24];
extern Sint32 pdgLogic;
extern Uint8 pdgThOn;
extern Uint8 pdgThOff;
extern const char pad_no_device[];
extern const Sint32 pad_gun_ports[4];
extern Uint8 pad_l_pressed[24];
extern Uint8 pad_r_pressed[24];

void _pd_peripheral_set_null(PDS_PERIPHERAL *per);
void pdExecPeripheralServerUser(void);

void pdInitPeripheralEx(Sint32 logic, Sint32 *permap, void **recvbuf,
                        void *sendbuf, Sint32 num)
{
    Sint32 i;

    pdgLogic = logic;
    pdgKaedeInitFlag = 0;
    pdgEnableSupport = 1;
    pdgGunMode = 0;
    memset(pdgPeripheral, 0, sizeof(pdgPeripheral));
    if (sendbuf != NULL && recvbuf != NULL) {
        pdgKaedeInitFlag = 1;
        kdInitSystemEx(permap, recvbuf, sendbuf, num);
    }
    for (i = 0; i < 24; i++) {
        pdgPeripheral[i].info = (void *)kdGetDeviceInfo(i);
        _pd_peripheral_set_null(&pdgPeripheral[i]);
        pdgPerError[i] = 0;
        pad_l_pressed[i] = 0;
        pad_r_pressed[i] = 0;
    }
    pdgThOn = 192;
    pdgThOff = 160;
}

void _pd_peripheral_set_null(PDS_PERIPHERAL *per)
{
    per->id = 0;
    per->support = 0;
    if (pdgLogic == 0) {
        per->on = 0;
        per->off = 0xffffffff;
        per->press = 0;
        per->release = 0;
    } else {
        per->on = 0xffffffff;
        per->off = 0;
        per->press = 0xffffffff;
        per->release = 0xffffffff;
    }
    per->x1 = per->y1 = per->x2 = per->y2 = per->l = per->r = 0;
    per->extend = NULL;
    per->name = (char *)pad_no_device;
}

void FUN_0c14b704(PDS_PERIPHERAL *per, const KDS_DEVICE *device, Sint32 port)
{
    Uint32 on;
    Uint8 *data;

    data = device->recvdata;
    data = data + 8;
    on = data[0] | data[1] << 8 | 0xffff0000;
    if (data[3] >= pdgThOn) {
        on &= ~(1 << 17);
        pad_l_pressed[port] = 1;
    } else if (data[3] <= pdgThOff) {
        on |= (1 << 17);
        pad_l_pressed[port] = 0;
    } else if (pad_l_pressed[port]) {
        on &= ~(1 << 17);
    }
    if (data[2] >= pdgThOn) {
        on &= ~(1 << 16);
        pad_r_pressed[port] = 1;
    } else if (data[2] <= pdgThOff) {
        on |= (1 << 16);
        pad_r_pressed[port] = 0;
    } else if (pad_r_pressed[port]) {
        on &= ~(1 << 16);
    }
    if (pdgLogic == 0) {
        on ^= 0xffffffff;
    }
    per->on = on;
    per->r = (per->support & (1 << 16)) ? data[2] : 0;
    per->l = (per->support & (1 << 17)) ? data[3] : 0;
    per->x1 = (per->support & (1 << 18)) ? data[4] - 128 : 0;
    per->y1 = (per->support & (1 << 19)) ? data[5] - 128 : 0;
    per->x2 = (per->support & (1 << 20)) ? data[6] - 128 : 0;
    per->y2 = (per->support & (1 << 21)) ? data[7] - 128 : 0;
}

Uint32 convert_support(Uint32 support)
{
    Uint32 type_a = (support >> 10) & 0x3fff00;

    if (support & (1 << 17)) {
        type_a |= 0xf0;
    }
    if (support & (1 << 16)) {
        type_a |= 0x0f;
    }
    return type_a;
}

void _pd_peripheral_set_id(PDS_PERIPHERAL *per, const KDS_DEVICEINFO *info)
{
    KDS_CONTROLLERINFO controller;

    if (info->function & 1) {
        if (kdDevGetControllerInfo(&controller, info) < 0) {
            per->support = 0;
            per->id = 0;
            return;
        }
    }
    if (kdGetDriverMode(5) == 1) {
        per->support = convert_support(controller.button);
    } else {
        per->support = controller.button;
    }
    per->id = per->support;
    per->name = (char *)info->product_name;
}

Sint32 _pd_peripheral_error(PDS_PERIPHERAL *per, const KDS_DEVICEINFO *info,
                            const KDS_DEVICE *device)
{
    switch (device->response) {
    case 0xfc:
        return (Sint32)0xff0000fc;
    case 0xff:
    case 8:
    case 5:
    case 6:
    case 0:
        return 0;
    default:
        return (Sint32)0xff000000;
    }
}

void US_0c149a1e(void)
{
    if (pdgAutoServer) {
        pdExecPeripheralServerUser();
    }
}

void pdExecPeripheralServerUser(void)
{
    Sint32 i;
    Sint32 count;
    const KDS_DEVICE *device;
    const KDS_DEVICEINFO *info;
    PDS_PERIPHERAL *per;
    Uint32 changed;

    for (i = 0, count = 0; i < 24; i++, count++) {
        device = kdGetDevice(i);
        info = kdGetDeviceInfo(i);
        per = &pdgPeripheral[i];
        per->info = (void *)info;
        per->old = per->on;
        pdgPerError[i] = _pd_peripheral_error(per, info, device);
        if (i % 6 == 0) {
            if ((info->function & 0x21) && device->connect == 0 &&
                device->response == 8) {
                _pd_peripheral_set_id(per, info);
                FUN_0c14b704(per, device, i);
            } else {
                _pd_peripheral_set_null(per);
            }
            per->off = ~per->on;
            if (pdgLogic == 0) {
                changed = per->old ^ per->on;
                per->press = per->on & changed;
                per->release = changed & per->off;
            } else {
                changed = per->old ^ per->on;
                changed ^= 0xffffffff;
                per->press = per->on | changed;
                per->release = changed | per->off;
            }
        } else {
            per->name = (char *)info->product_name;
        }
    }
}

const PDS_PERIPHERAL *pdGetPeripheral(Uint32 port)
{
    return &pdgPeripheral[port];
}

void pdExitPeripheral(void)
{
    Sint32 i;

    if (pdgKaedeInitFlag) {
        kdExitSystem();
    }
    memset(pdgPeripheral, 0, sizeof(pdgPeripheral));
    for (i = 0; i < 24; i++) {
        _pd_peripheral_set_null(&pdgPeripheral[i]);
        pdgPerError[i] = 0;
    }
}

Sint32 pdGetPeripheralError(Uint32 port)
{
    return pdgPerError[port];
}

const void *pdGetPeripheralInfo(Uint32 port)
{
    return (const void *)kdGetDeviceInfo(port);
}

void pdSetMode(Sint32 mode)
{
    kdSetDriverMode(5, mode);
}

Sint32 pdGetMode(void)
{
    return kdGetDriverMode(5);
}

void pdSetOptimize(Uint32 count)
{
    kdSetDriverMode(0, count);
}

Uint32 pdGetOptimize(void)
{
    return kdGetDriverMode(0);
}

void pdSetThreshold(Uint8 on, Uint8 off)
{
    pdgThOn = on;
    pdgThOff = off;
}

void pdGunEnter(Uint32 portbit)
{
    if (portbit) {
        kdSetDriverMode(8, portbit);
        kdSetDriverMode(9, -1);
        pdgGunMode = portbit;
    }
}

void pdGunLeave(void)
{
    kdSetDriverMode(8, 0);
    kdSetDriverMode(9, 0);
    kdSetHandler(pdgGunHandlerNo, NULL);
    pdgGunMode = 0;
}

Sint32 pdGunCheck(void)
{
    return kdGetDriverMode(8);
}

void pdGunGetPosition(Sint32 *x, Sint32 *y)
{
    kdGetGunPosition(x, y);
}

void pdGunSetFlashColor(Uint32 color)
{
    kdSetDriverMode(9, color);
}

Uint32 pdGunGetFlashColor(void)
{
    return kdGetDriverMode(9);
}

Sint32 pdGunGetLatchedPort(void)
{
    Sint32 port = kdGetGunLatchedPort();

    if (port > 0) {
        port = pad_gun_ports[port];
    }
    return port;
}
