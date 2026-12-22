void KyaCamera(int a)
{
    void (*t[2])() = {camGetOnScript, camGetOffScript};
    void (*f)();

    f = t[a];
    f();
}
