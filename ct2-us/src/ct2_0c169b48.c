/* @unit 0C169B48-0C169B78 */
extern int _builtin_get_imask(void);
extern void _builtin_set_imask(int);

void FUN_0c16ba68(a4)
int a4;
{
    *(unsigned int *)((a4 + 0x0)) = (_builtin_get_imask());
    _builtin_set_imask(0xF);
}

void FUN_0c16ba80(a4)
int a4;
{
    _builtin_set_imask(*(int *)a4);
}
