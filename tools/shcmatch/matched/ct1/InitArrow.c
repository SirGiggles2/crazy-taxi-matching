void InitArrow(Vec3f *pos)
{
    ArrowPos = *pos;
    ArrowState = 0;
    ArrowF50 = 0.0f;
    ArrowDist = 100.0f;
    ArrowI58 = 0;
    ArrowGrid = CheckAreaGrid(pos, Car_Data[0].grid);
}
