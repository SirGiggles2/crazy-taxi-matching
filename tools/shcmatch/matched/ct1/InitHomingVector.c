void InitHomingVector(HOMING *a4, HVEC *a5)
{
    a4->a = a4->c = *a5;
    a4->b = *(HVEC *)0x0C095B68;
    a4->d = 1.0f;
    a4->e = 0.0f;
}
