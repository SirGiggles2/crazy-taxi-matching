/* @unit 0C168E34-0C168E64 */
extern int _builtin_get_imask(void);
extern void _builtin_set_imask(int);

void FUN_0c16ad54(a4)
int a4;
{
    *(unsigned int *)((a4 + 0x0)) = (_builtin_get_imask());
    _builtin_set_imask(0xF);
}

void FUN_0c16ad6c(a4)
int a4;
{
    _builtin_set_imask(*(int *)a4);
}
