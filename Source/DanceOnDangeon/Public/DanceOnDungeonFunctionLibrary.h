// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DanceOnDangeonCore.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "DanceOnDungeonTypes.h"
#include "DanceOnDungeonFunctionLibrary.generated.h"

class ATrapActorBase;

/**
 * 
 */
UCLASS()
class DANCEONDANGEON_API UDanceOnDungeonFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
	UFUNCTION(BlueprintPure, Category="DanceOnDungeon")
	static int32 GetBeatsPerMeasure(const ETimeSignature TimeSignature);

	UFUNCTION(BlueprintPure, Category="DanceOnDungeon")
	static ETimeSignature GetTimeSignatureByBeatsPerMeasure(const int32 BeatsPerMeasure);

	UFUNCTION(BlueprintPure, Category="DanceOnDungeon")
	static int32 GetDeltaPositionByInputDirection(const EInputDirection InputDirection);

	UFUNCTION(BlueprintCallable, Category="DanceOnDungeon")
	static void CreateSafetyPositionTransition(const TArray<EInputDirection>& InputDirectionList, TArray<int32>& OutSafetyPositionTransition);

	UFUNCTION(BlueprintCallable, Category="DanceOnDungeon")
	static void SpawnTraps(const UObject* WorldContextObject, const FTrapSpawnInfo& TrapSpawnInfo, TArray<ATrapActorBase*>& OutTrapActors);
};
