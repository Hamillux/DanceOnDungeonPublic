// Fill out your copyright notice in the Description page of Project Settings.


#include "DanceOnDungeonFunctionLibrary.h"
#include "TrapActorBase.h"

int32 UDanceOnDungeonFunctionLibrary::GetBeatsPerMeasure(const ETimeSignature TimeSignature)
{
    switch(TimeSignature)
    {
        case ETimeSignature::TS3_4:
            return 3;
        case ETimeSignature::TS4_4:
            return 4;
    }

    UE_LOG(LogDanceOnDangeon, Display, TEXT("[UDanceOnDungeonFunctionLibrary::GetBeatsPerMeasure] Invalid TimeSignature"));
    return 4;
}

ETimeSignature UDanceOnDungeonFunctionLibrary::GetTimeSignatureByBeatsPerMeasure(const int32 BeatsPerMeasure)
{
    switch(BeatsPerMeasure)
    {
        case 3:
            return ETimeSignature::TS3_4;
        case 4:
            return ETimeSignature::TS4_4;
    }

    UE_LOG(LogDanceOnDangeon, Display, TEXT("[UDanceOnDungeonFunctionLibrary::GetTimeSignatureByBeatsPerMeasure] Invalid BeatsPerMeasure"));
    return ETimeSignature::TS4_4;
}

int32 UDanceOnDungeonFunctionLibrary::GetDeltaPositionByInputDirection(const EInputDirection InputDirection)
{
    switch(InputDirection)
    {
        case EInputDirection::Right:
            return 1;
        case EInputDirection::Left:
            return -1;
        case EInputDirection::Up:
            return 0;
        case EInputDirection::Down:
            return 0;
    }

    UE_LOG(LogDanceOnDangeon, Display, TEXT("[UDanceOnDungeonFunctionLibrary::GetDeltaPositionByInputDirection] Invalid InputDirection"));
    return 0;
}

void UDanceOnDungeonFunctionLibrary::CreateSafetyPositionTransition(const TArray<EInputDirection> &InputDirectionList, TArray<int32> &OutSafetyPositionTransition)
{
    OutSafetyPositionTransition.Empty();

    int32 CurrentPosition = 0;

    for(int32 i = 0; i < InputDirectionList.Num(); i++)
    {
        const EInputDirection InputDirection = InputDirectionList[i];
        CurrentPosition += GetDeltaPositionByInputDirection(InputDirection);
        OutSafetyPositionTransition.Add(CurrentPosition);
    }
}

void UDanceOnDungeonFunctionLibrary::SpawnTraps(const UObject* WorldContextObject, const FTrapSpawnInfo &TrapSpawnInfo, TArray<ATrapActorBase *> &OutTrapActors)
{
    if(!IsValid(WorldContextObject))
    {
        UE_LOG(LogDanceOnDangeon, Display, TEXT("[UDanceOnDungeonFunctionLibrary::SpawnTraps] Invalid WorldContextObject"));
        return;
    }

    if(TrapSpawnInfo.InputDirectionList[0] != EInputDirection::Right)
    {
        UE_LOG(LogDanceOnDangeon, Display, TEXT("[UDanceOnDungeonFunctionLibrary::SpawnTraps] Invalid InputDirectionList"));
        return;
    }

    auto GetTrapSpawnPosition = [&](const int32 Position) -> FVector
    {
        return TrapSpawnInfo.PlayerStartLocation + TrapSpawnInfo.RightDirection * Position * TrapSpawnInfo.TrapSpacing;
    };

    auto GetTrapClassByInputDirection = [&](const EInputDirection InputDirection) -> TSubclassOf<ATrapActorBase>
    {
        switch(InputDirection)
        {
            case EInputDirection::Right:
            case EInputDirection::Left:
                return TrapSpawnInfo.FloorTrapClass;
            case EInputDirection::Up:
                return TrapSpawnInfo.ArrowTrapClass;
            case EInputDirection::Down:
                return TrapSpawnInfo.PendulumTrapClass;
            default:
                break;
        }

        return nullptr;
    };

    // この関数でのみ使用する一時ID
    TMap<TSubclassOf<ATrapActorBase>, int32> TrapClassToTempIDMap;
    {
        int32 TempID = 1;
        TrapClassToTempIDMap.Add(TrapSpawnInfo.FloorTrapClass, TempID);

        if(TrapClassToTempIDMap.Find(TrapSpawnInfo.ArrowTrapClass) == nullptr)
        {
            TempID <<= 1;
            TrapClassToTempIDMap.Add(TrapSpawnInfo.ArrowTrapClass, TempID);
        }

        if(TrapClassToTempIDMap.Find(TrapSpawnInfo.PendulumTrapClass) == nullptr)
        {
            TempID <<= 1;
            TrapClassToTempIDMap.Add(TrapSpawnInfo.PendulumTrapClass, TempID);
        }
    }

    TArray<int32> SafetyPositionTransition;
    CreateSafetyPositionTransition(TrapSpawnInfo.InputDirectionList, SafetyPositionTransition);

    // キーはトラップ位置. 値はスポーン済みトラップの一時IDのビット和
    TMap<int32, int32> SpawnedTraps;
    
    for(int32 i = 0; i < SafetyPositionTransition.Num(); i++)
    {        
        const EInputDirection InputDirection = TrapSpawnInfo.InputDirectionList[i];
        const int32 NextPosition = SafetyPositionTransition[i];

        const TSubclassOf<ATrapActorBase> TrapClass = GetTrapClassByInputDirection(InputDirection);
        const int32 TrapTempID = *TrapClassToTempIDMap.Find(TrapClass);

        if((SpawnedTraps.FindOrAdd(NextPosition, 0) & TrapTempID) == 0)
        {
            const FTransform SpawnTransform = FTransform(TrapSpawnInfo.TrapRotation, GetTrapSpawnPosition(NextPosition));
            ATrapActorBase* SpawnedTrap =  
                WorldContextObject->GetWorld()->SpawnActor<ATrapActorBase>(TrapClass, SpawnTransform);

            SpawnedTrap->SetTrapPosition(NextPosition);

            OutTrapActors.Add(SpawnedTrap);
            SpawnedTraps.FindOrAdd(NextPosition) |= TrapTempID;
        }
    }
}
