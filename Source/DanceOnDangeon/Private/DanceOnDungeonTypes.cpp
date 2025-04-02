#include "DanceOnDungeonTypes.h"

float FRhythmicSymbol::GetSymbolDuration(const float BPM) const
{
    if(BPM <= 0.f)
    {
        return 0.f;
    }
    return 1000.0 * (60.0 * 4.0 / (BPM * N)) * (bDotted ? 1.5 : 1.0);
}