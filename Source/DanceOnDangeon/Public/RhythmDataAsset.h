// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DanceOnDangeonCore.h"
#include "Engine/DataAsset.h"
#include "DanceOnDungeonTypes.h"
#include "RhythmDataAsset.generated.h"

/**
 * リズムデータアセット
 */
UCLASS()
class DANCEONDANGEON_API URhythmDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UFUNCTION(CallInEditor, meta=(DisplayName="OutputLog"), Category="Rhythm Data Asset")
	void PrintDivisionsToOutputLog() const;

	UFUNCTION(BlueprintPure, Category="Rhythm Data Asset")
	int32 GetNumNotes() const;

	UFUNCTION(BlueprintCallable, Category="Rhythm Data Asset")
	void GetNoteTimeMsList(const float BPM, TArray<int32>& OutNoteTimeMsList) const;

	UFUNCTION(BlueprintCallable, Category="Rhythm Data Asset")
	int32 GetRequiredMeasures() const;

	UFUNCTION(BlueprintCallable, Category="Rhythm Data Asset")
	float GetMeasureDurationMs(const float BPM) const;

	UFUNCTION(BlueprintPure, Category="Rhythm Data Asset")
	float GetRequiredMeasuresDurationMs(const float BPM) const;

	UFUNCTION(BlueprintCallable, Category="Rhythm Data Asset")
	int32 GetBeatsPerMeasure() const;

	UFUNCTION(BlueprintCallable, Category="Rhythm Data Asset")
	bool IsValidRhythmData() const;

	UFUNCTION(BlueprintCallable, Category="Rhythm Data Asset")
	float GetMinSymbolDuration(const float BPM) const;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta=(DisplayPriority=0), Category="Rhythm Data Asset")
	ETimeSignature TimeSignature = ETimeSignature::TS4_4;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Rhythm Data Asset")
    TArray<FRhythmicSymbol> Symbols = {};

private:
	int32 GetDivisions() const;
	int32 GetTotalDurationInDivisions() const;
	bool CheckValidity(const int32 Divisions, const int32 TotalDurationInDivisions) const;
};
