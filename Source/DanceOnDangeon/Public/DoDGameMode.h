// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameMode.h"
#include "DanceOnDungeonTypes.h"
#include "DoDGameMode.generated.h"

/**
 * 
 */
UCLASS()
class DANCEONDANGEON_API ADoDGameMode : public AGameMode
{
	GENERATED_BODY()

public:
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FMainGamePartChangedSignature, const EDoDMainGamePart, NewPart);

	UPROPERTY(BlueprintAssignable, Category = "DanceOnDungeon")
	FMainGamePartChangedSignature OnMainGamePartChanged;

	UFUNCTION(BlueprintCallable, BlueprintImplementableEvent, Category = "DanceOnDungeon")
	void AddJudgeResult(const EJudgeType JudgeType, const EJudgeTiming JudgeTiming);

	UFUNCTION(BlueprintPure, BlueprintImplementableEvent, Category = "DanceOnDungeon")
	FVector GetSafetyPosition(const int32 PositionIndex);

	UFUNCTION(BlueprintCallable, BlueprintImplementableEvent, Category = "DanceOnDungeon")
	void PauseGameDOD();

	UFUNCTION(BlueprintCallable, BlueprintImplementableEvent, Category = "DanceOnDungeon")
	void ResumeGameDOD();

	UFUNCTION(BlueprintPure, BlueprintImplementableEvent, Category = "DanceOnDungeon")
	void IsGamePausedDOD(bool& bIsPaused);
	
	UFUNCTION(BlueprintCallable, Category = "DanceOnDungeon")
	void SetMainGamePart(const EDoDMainGamePart NewMainGamePart);

	UFUNCTION(BlueprintPure, Category = "DanceOnDungeon")
	EDoDMainGamePart GetMainGamePart() const;

private:
	EDoDMainGamePart MainGamePart = EDoDMainGamePart::None;
};
