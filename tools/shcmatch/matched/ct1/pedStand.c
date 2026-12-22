void pedStand(int a4)
{

    (((struct o50_uint *)(a4))->v) = 0x1;
    *(unsigned int *)((a4 + 0x20)) = 0x0;
    *(Stk3 *)(a4 + 0xC) = *(Stk3 *)a4;
    *(short *)((a4 + 0x1A)) = *(short *)((a4 + 0x18));
}
