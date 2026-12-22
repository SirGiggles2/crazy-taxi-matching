int mwlRnaAddFlshPos(int a4)
{
    int z;
    (((struct o50_uint *)(a4))->v) = ((int)((int)(((((struct o50_int *)(a4))->v)) + ((((struct o58_int *)(a4))->v))) % (int)(*(int *)((a4 + 0x28)))));
    z = 0;
    (((struct o54_int *)(a4))->v) += (((struct o58_int *)(a4))->v);
    (((struct o58_uint *)(a4))->v) = z;
    return 0x58;
}
