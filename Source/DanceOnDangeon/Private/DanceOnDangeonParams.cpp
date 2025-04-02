#include "DanceOnDangeonParams.h"
#include "Kismet/KismetStringLibrary.h"

float UDanceOnDangeonParams::GetJudgeWidth(const EJudgeType JudgeType) const
{
    const float* pWidth = JudgeWidths.Find(JudgeType);
    if(pWidth == nullptr)
    {
        const FString JudgeTypeString = StaticEnum<EJudgeType>()->GetValueAsString(JudgeType);
        UE_LOG(LogDanceOnDangeon, Warning, TEXT("Width is not set. (JudgeType==%s)"), *JudgeTypeString);
        return 0.f;
    }
    return JudgeWidths[JudgeType];
}

void UDanceOnDangeonParams::GetJudgeTypeAndWidthSortedList(TArray<EJudgeType> &OutJudgeTypeList, TArray<float> &OutJudgeWidthList) const
{
    OutJudgeTypeList.Empty();
    OutJudgeWidthList.Empty();

    TMap<EJudgeType, float> CopiedMap = JudgeWidths;
    CopiedMap.ValueSort([](const float& A, const float& B)
    {
        return A < B;
    });

    for(auto& Pair : CopiedMap)
    {
        OutJudgeTypeList.Add(Pair.Key);
        OutJudgeWidthList.Add(Pair.Value);
    }
}

int32 UDanceOnDangeonParams::GetJudgeScore(const EJudgeType JudgeType) const
{
    const int32* pScore = Scores.Find(JudgeType);
    if(pScore == nullptr)
    {
        const FString JudgeTypeString = StaticEnum<EJudgeType>()->GetValueAsString(JudgeType);
        UE_LOG(LogDanceOnDangeon, Warning, TEXT("Score is not set. (JudgeType==%s)"), *JudgeTypeString);
        return 0.f;
    }

    return *pScore;
}

void UDanceOnDangeonParams::GetJudgeByTimeDiff(const int32 TimeDiffMsFromJust, EJudgeType &OutJudgeType, EJudgeTiming &OutJudgeTiming) const
{
    OutJudgeTiming = [&]() -> EJudgeTiming
    {
        if(TimeDiffMsFromJust < 0)
        {
            return EJudgeTiming::Fast;
        }
        else if(TimeDiffMsFromJust > 0)
        {
            return EJudgeTiming::Slow;
        }
        return EJudgeTiming::Just;
    }();

    TArray<EJudgeType> JudgeTypeList;
    TArray<float> JudgeWidthList;
    GetJudgeTypeAndWidthSortedList(JudgeTypeList, JudgeWidthList);

    for(int32 i = 0; i < JudgeTypeList.Num(); ++i)
    {
        const EJudgeType JudgeType = JudgeTypeList[i];
        const float JudgeWidth = JudgeWidthList[i];
        if(FMath::Abs(TimeDiffMsFromJust) <= JudgeWidth)
        {
            OutJudgeType = JudgeType;
            return;
        }
    }

    OutJudgeType = EJudgeType::None;
}

float UDanceOnDangeonParams::GetOffset(const EOffsetType OffsetType) const
{
    return Offsets[OffsetType];
}

void UDanceOnDangeonParams::SetOffset(const EOffsetType OffsetType, const float OffsetValue)
{
    Offsets[OffsetType] = OffsetValue;
}
