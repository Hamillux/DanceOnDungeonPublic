// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DanceOnDangeonCore.h"
#include "Engine/DataAsset.h"
#include "DanceOnDungeonTypes.h"
#include "Containers/Map.h"
#include "DanceOnDangeonParams.generated.h"

class UAkSwitchValue;

UCLASS()
class DANCEONDANGEON_API UDanceOnDangeonParams : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, EditFixedSize, meta=(ToolTip="判定幅. ジャストタイミング±(判定幅)が判定範囲となる."))
	TMap<EJudgeType, float> JudgeWidths = 
	{
		{EJudgeType::Perfect, 42},
		{EJudgeType::Great, 84},
		{EJudgeType::Good, 100},
		{EJudgeType::Bad, 120},
		{EJudgeType::Miss, 150}
	};
	UFUNCTION(BlueprintPure, meta=(ToolTip="指定の判定タイプの判定幅を取得する."), Category="DanceOnDangeon")
	float GetJudgeWidth(const EJudgeType JudgeType) const;

	UFUNCTION(BlueprintCallable, meta=(ToolTip="判定タイプと判定幅のリストを, 判定幅で昇順ソートしたものを取得する."), Category="DanceOnDangeon")
	void GetJudgeTypeAndWidthSortedList(TArray<EJudgeType>& OutJudgeTypeList, TArray<float>& OutJudgeWidthList) const;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, EditFixedSize, meta=(ToolTip="スコア"))
	TMap<EJudgeType, int32> Scores = 
	{
		{EJudgeType::Perfect, 250},
		{EJudgeType::Great, 200},
		{EJudgeType::Good, 150},
		{EJudgeType::Bad, 100}
	};
	UFUNCTION(BlueprintPure, meta=(ToolTip="指定の判定タイプのスコアを取得する."), Category="DanceOnDangeon")
	int32 GetJudgeScore(const EJudgeType JudgeType) const;

	UFUNCTION(BlueprintCallable, meta=(ToolTip="ジャストタイミングからの時間差によって判定タイプと判定タイミングを取得する."), Category="DanceOnDangeon")
	void GetJudgeByTimeDiff(const int32 TimeDiffMsFromJust, EJudgeType& OutJudgeType, EJudgeTiming& OutJudgeTiming) const;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, EditFixedSize)
	TMap<EOffsetType, float> Offsets = 
	{
		{EOffsetType::Input, 0.f},
		{EOffsetType::TrapSFX, 0.f},
		{EOffsetType::TrapAction, 0.f}
	};
	UFUNCTION(BlueprintPure, Category="DanceOnDangeon")
	float GetOffset(const EOffsetType OffsetType) const;

	UFUNCTION(BlueprintCallable, Category="DanceOnDangeon")
	void SetOffset(const EOffsetType OffsetType, const float OffsetValue);

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	int32 MinNumMeasures = 2;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TMap<UAkSwitchValue*, float> AkSwitch_BPM_Map;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TMap<UAkSwitchValue*, ETimeSignature> AkSwitch_TimeSignature_Map;
};
