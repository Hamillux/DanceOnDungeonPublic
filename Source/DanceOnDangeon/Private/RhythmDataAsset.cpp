#include "RhythmDataAsset.h"

void URhythmDataAsset::PrintDivisionsToOutputLog() const
{
    const int32 Divisions = GetDivisions();
    const int32 TotalDurationInDivisions = GetTotalDurationInDivisions();

    FString ObjectName;
    GetName(ObjectName);

    bool IsValid = CheckValidity(Divisions, TotalDurationInDivisions);

    UE_LOG
    (
        LogDanceOnDangeon, Display,
        TEXT("[%s] Divisions: %d, TotalDuration:%d, Measures:%d, Valid:%s, Notes=%d"),
        *ObjectName,
        Divisions,
        TotalDurationInDivisions,
        GetRequiredMeasures(),
        (IsValid? TEXT("True"):TEXT("False")),
        GetNumNotes()
    );
}

int32 URhythmDataAsset::GetNumNotes() const
{
    int32 NumNotes = 0;
    for(auto& Symbol : Symbols)
    {
        if(!Symbol.bIsRest)
        {
            NumNotes++;
        }
    }

    return NumNotes;
}

void URhythmDataAsset::GetNoteTimeMsList(const float BPM, TArray<int32> &OutNoteTimeMsList) const
{
    if(BPM <= 0 || !IsValidRhythmData())
    {
        return;
    }

    const int32 Divisions = GetDivisions();
    const int32 TotalDuration = GetTotalDurationInDivisions();
    const int32 MeasureTime = GetMeasureDurationMs(BPM);

    int32 CurrentTime = 0;
    for(auto& Symbol : Symbols)
    {
        if(!Symbol.bIsRest)
        {
            OutNoteTimeMsList.Add(CurrentTime);
        }

        CurrentTime += Symbol.GetSymbolDuration(BPM);
    }
}

int32 URhythmDataAsset::GetRequiredMeasures() const
{
    const int32 BeatsPerMeasure = GetBeatsPerMeasure();
    const int32 TotalDuration = GetTotalDurationInDivisions();
    const int32 Divisions = GetDivisions();
    const int32 MeasuresNum = FMath::CeilToInt32(float(TotalDuration*4)/float(Divisions*BeatsPerMeasure));

    return MeasuresNum;
}

float URhythmDataAsset::GetMeasureDurationMs(const float BPM) const
{
    const int32 BeatsPerMeasure = GetBeatsPerMeasure();
    const int32 BeatTime = 1000.f * 60.f / BPM;
    return BeatTime * BeatsPerMeasure;
}

float URhythmDataAsset::GetRequiredMeasuresDurationMs(const float BPM) const
{
    if(BPM <= 0.f)
    {
        UE_LOG(LogDanceOnDangeon, Warning, TEXT("[%s] Invalid BPM"), *GetName());
        return 0;
    }

    const int32 RequiredMeasures = GetRequiredMeasures();
    UE_LOG(LogDanceOnDangeon, Log, TEXT("RequiredMeasures=%d, BPM=%.f, MeasureTime:%.f"), RequiredMeasures, BPM, GetMeasureDurationMs(BPM));
    return RequiredMeasures * GetMeasureDurationMs(BPM);
}

int32 URhythmDataAsset::GetBeatsPerMeasure() const
{
    switch(TimeSignature)
    {
        case ETimeSignature::TS3_4:
            return 3;
        case ETimeSignature::TS4_4:
            return 4;
    }
    return 4;
}

bool URhythmDataAsset::IsValidRhythmData() const
{
    return CheckValidity(GetDivisions(), GetTotalDurationInDivisions());
}

float URhythmDataAsset::GetMinSymbolDuration(const float BPM) const
{
    if(BPM <= 0 || !IsValidRhythmData())
    {
        return 0.f;
    }

    float MinDuration = Symbols[0].GetSymbolDuration(BPM);
    for(auto& Symbol : Symbols)
    {
        MinDuration = FMath::Min(MinDuration, Symbol.GetSymbolDuration(BPM));
    }

    return MinDuration;
}

int32 URhythmDataAsset::GetDivisions() const
{
    int32 LCM = 1;
    for(auto& RhythmicSymbol : Symbols)
    {
        if(RhythmicSymbol.bDotted)
        {
            LCM = FMath::LeastCommonMultiplier(LCM, RhythmicSymbol.N*2);
        }
        else
        {
            LCM = FMath::LeastCommonMultiplier(LCM, RhythmicSymbol.N);
        }
    }

    return LCM;
}

int32 URhythmDataAsset::GetTotalDurationInDivisions() const
{
    const int32 CalcedDivisions = GetDivisions();

    int32 TotalDuration = 0;
    for(auto& RhythmicSymbol : Symbols)
    {
        if(RhythmicSymbol.bDotted)
        {
            TotalDuration += (CalcedDivisions / (RhythmicSymbol.N*2)) * 3;
        }
        else
        {
            TotalDuration += CalcedDivisions / RhythmicSymbol.N;
        }
    }

    return TotalDuration;
}

bool URhythmDataAsset::CheckValidity(const int32 Divisions, const int32 TotalDurationInDivisions) const
{
    if(Symbols.Num() == 0)
    {
        UE_LOG(LogDanceOnDangeon, Warning, TEXT("[%s] RhythmData is empty"), *GetName());
        return false;
    }
    // Denominator/Numerator拍子
    int32 MeasureTimeNumerator = 4;
    int32 MeasureTimeDenominator = 0;
    switch(TimeSignature)
    {
    // 3/4
    case ETimeSignature::TS3_4:
        MeasureTimeDenominator = 3;
        break;

    // 4/4
    case ETimeSignature::TS4_4:
        MeasureTimeDenominator = 4;
        break;

    default:
        break;
    }

    return (TotalDurationInDivisions*MeasureTimeNumerator) % (Divisions*MeasureTimeDenominator) == 0;
}
