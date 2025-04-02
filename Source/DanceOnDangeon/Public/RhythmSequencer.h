// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DanceOnDungeonTypes.h"
#include "Math/NumericLimits.h"
#include "RhythmSequencer.generated.h"

class UAkComponent;
class URhythmDataAsset;
class UAkAudioEvent;

USTRUCT(BlueprintType)
struct FNoteEventParams
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	int32 NoteIndexWithInCycle;

	UPROPERTY(BlueprintReadOnly)
	int32 CycleIndex;

	UPROPERTY(BlueprintReadOnly)
	int32 TimeErrorMs;
};

USTRUCT(BlueprintType)
struct FBeatEventParams
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	int32 BeatIndexWithInCycle;

	UPROPERTY(BlueprintReadOnly)
	int32 CycleIndex;

	UPROPERTY(BlueprintReadOnly)
	int32 TimeErrorMs;
};

USTRUCT(BlueprintType)
struct FCycleBeginEventParams
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	int32 CycleIndex;

	UPROPERTY(BlueprintReadOnly)
	int32 TimeErrorMs;
};

USTRUCT(BlueprintType)
struct FCycleEndEventParams
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly)
	int32 CycleIndex;

	UPROPERTY(BlueprintReadOnly)
	int32 TimeErrorMs;
};

USTRUCT(BlueprintType)
struct FRhythmSequencerSetupParams
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	URhythmDataAsset* RhythmDataAsset;

	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float BPM;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (ToolTip = "BeginRhythmSequence呼び出しから最初のサイクルの開始までの時間. ミリ秒単位."))
	int32 FirstCycleStartSequenceTimeMs;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta = (ToolTip = "終了サイクルのインデックス. -1の場合はエンドレス."))
	int32 LastCycleIndex;
};

/**
 * SequenceTime: BeginRhythmSequence呼び出しからの経過時間
 * CycleOriginSequenceTime: 最初のサイクル開始からの経過時間
 * CycleTime: サイクル開始からの経過時間. サイクルをまたぐと0に戻る.
 */
UCLASS(BlueprintType)
class DANCEONDANGEON_API ARhythmSequencer : public AActor
{
	GENERATED_BODY()
	
public:
	ARhythmSequencer();

	virtual void Tick(float DeltaTime) override;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnEndRhythmSequenceSignature);
	
	UPROPERTY(BlueprintAssignable, Category = "Rhythm Sequencer")
	FOnEndRhythmSequenceSignature OnEndRhythmSequence;

	UFUNCTION(BlueprintCallable, Category = "Rhythm Sequencer", meta = (ToolTip = "リズムシーケンスの設定を行う. BeginRhythmSequenceを呼び出す前に呼び出す必要がある."))
	void SetupRhythmSequence(const FRhythmSequencerSetupParams& SetupParams);

	UFUNCTION(BlueprintCallable, Category = "Rhythm Sequencer", meta = (ToolTip = "リズムシーケンスを開始する."))
	void BeginRhythmSequence(UAkAudioEvent* AkEventSilence);

	UFUNCTION(BlueprintCallable, Category = "Rhythm Sequencer", meta = (ToolTip = "リズムシーケンスを終了する. 再度BeginRhythmSequenceを呼び出す前にSetupRhythmSequenceを呼び出す必要がある."))
	void EndRhythmSequence();

	UFUNCTION(BlueprintCallable, Category = "Rhythm Sequencer", meta = (ToolTip = "リズムシーケンスを更新する."))
	void Update();

	UFUNCTION(BlueprintCallable, Category = "Rhythm Sequencer", meta = (ToolTip = "リズムシーケンスを一時停止する."))
	void Pause();

	UFUNCTION(BlueprintCallable, Category = "Rhythm Sequencer", meta = (ToolTip = "リズムシーケンスを再開する."))
	void Resume();

	UFUNCTION(BlueprintPure, Category = "Rhythm Sequencer", meta = (ToolTip = "リズムシーケンスが再生中かどうかを返す."))
	bool IsPlaying() const;

	UFUNCTION(BlueprintCallable, Category = "Rhythm Sequencer", meta = (ToolTip = "BeginRhythmSequence呼び出しからの経過時間をミリ秒単位で返す."))
	int32 GetSequenceTimeMs() const;

	UFUNCTION(BlueprintCallable, Category = "Rhythm Sequencer", meta = (ToolTip = "最初のサイクル開始からの経過時間をミリ秒単位で返す."))
	int32 GetCycleOriginSequenceTimeMs() const;
	
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnNoteSignature, const FNoteEventParams&, Params);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnBeatSignature, const FBeatEventParams&, Params);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCycleBeginSignature, const FCycleBeginEventParams&, Params);
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCycleEndSignature, const FCycleEndEventParams&, Params);

	UFUNCTION(BlueprintCallable, meta = ( DefaultToSelf="Object", ToolTip = "音符イベントを追加する"), Category = "Rhythm Sequencer")
	void AddNoteDelegate( UObject* Object, const FString& FunctionName , const int32 Offset = 0);

	UFUNCTION(BlueprintCallable, meta = ( DefaultToSelf="Object", ToolTip = "拍イベントを追加する"), Category = "Rhythm Sequencer")
	void AddBeatDelegate( UObject* Object, const FString& FunctionName , const int32 Offset = 0);

	UFUNCTION(BlueprintCallable, meta = ( DefaultToSelf="Object", ToolTip = "サイクル開始イベントを追加する"), Category = "Rhythm Sequencer")
	void AddCycleBeginDelegate( UObject* Object, const FString& FunctionName , const int32 Offset = 0);
	
	UFUNCTION(BlueprintCallable, meta = ( DefaultToSelf="Object", ToolTip = "サイクル終了イベントを追加する"), Category = "Rhythm Sequencer")
	void AddCycleEndDelegate( UObject* Object, const FString& FunctionName , const int32 Offset = 0);
	
	UFUNCTION(BlueprintCallable, Category = "Rhythm Sequencer", meta = (ToolTip = "次の音符イベントの時刻をミリ秒単位で返す. 時刻は最初のサイクル開始からの経過時間."))
	int32 GetNextNoteDelegateTimeMs() const;

	UFUNCTION(BlueprintCallable, Category = "Rhythm Sequencer", meta = (ToolTip = "次の拍イベントの時刻をミリ秒単位で返す. 時刻は最初のサイクル開始からの経過時間."))
	int32 GetNextBeatDelegateTimeMs() const;

	UFUNCTION(BlueprintCallable, Category = "Rhythm Sequencer", meta = (ToolTip = "次のサイクル開始イベントの時刻をミリ秒単位で返す. 時刻は最初のサイクル開始からの経過時間."))
	int32 GetNextCycleBeginDelegateTimeMs() const;

	UFUNCTION(BlueprintCallable, Category = "Rhythm Sequencer", meta = (ToolTip = "次のサイクル終了イベントの時刻をミリ秒単位で返す. 時刻は最初のサイクル開始からの経過時間."))
	int32 GetNextCycleEndDelegateTimeMs() const;

	UFUNCTION(BlueprintCallable, Category = "Rhythm Sequencer", meta = (ToolTip = "1サイクルに含まれる音符の数を返す."))
	int32 GetNotesPerCycle() const;

	UFUNCTION(BlueprintCallable, Category = "Rhythm Sequencer")
	int32 GetCycleOriginSequenceTimeMsByNoteIndex(const int32 NoteIndex) const;

	UFUNCTION(BlueprintCallable, Category = "Rhythm Sequencer")
	int32 GetCycleIndexByNoteIndex(const int32 NoteIndex) const;

	UFUNCTION(BlueprintPure, Category = "Rhythm Sequencer")
	float GetBeatDurationMs() const;

	UFUNCTION(BlueprintPure, Category = "Rhythm Sequencer")
	int32 GetBeatsPerMeasure() const;

	UFUNCTION(BlueprintPure, Category = "Rhythm Sequencer")
	int32 GetMeasuresPerCycle() const;

	UFUNCTION(BlueprintCallable, Category = "Rhythm Sequencer")
	int32 GetBeatsPerCycle() const;

	UFUNCTION(BlueprintCallable, Category = "Rhythm Sequencer")
	int32 GetCycleOriginSequenceTimeMsByBeatIndex(const int32 BeatIndex) const;

	UFUNCTION(BlueprintCallable, Category = "Rhythm Sequencer")
	int32 GetCycleIndexByBeatIndex(const int32 BeatIndex) const;

	UFUNCTION(BlueprintCallable, Category = "Rhythm Sequencer")
	int32 GetCycleDurationMs() const;

	UFUNCTION(BlueprintCallable, Category = "Rhythm Sequencer")
	int32 GetCycleStartSequenceTimeMs(const int32 CycleIndex) const;

	UFUNCTION(BlueprintCallable, Category = "Rhythm Sequencer")
	int32 GetCycleEndSequenceTimeMs(const int32 CycleIndex) const;

private:
	template<typename InDelegateSignature>
	struct FDelegateSchedule
	{
		using DelegateSignature = InDelegateSignature;
		TArray<int32> OffsetList;
		int32 NextOffsetIndex;
		TMap<int32, InDelegateSignature> OffsetToDelegateMap;
		TMap<int32, int32> OffsetToNextBroadcastIndexMap;

		void OnBeginRhythmSequence()
		{
			OffsetList.Sort();
			NextOffsetIndex = 0;
			for(auto& OffsetAndBroadCastIndexPair : OffsetToNextBroadcastIndexMap)
			{
				OffsetAndBroadCastIndexPair.Value = 0;
			}
		}

		void Clear()
		{
			OffsetList.Empty();
			NextOffsetIndex = 0;
			OffsetToDelegateMap.Empty();
			OffsetToNextBroadcastIndexMap.Empty();
		}

		void AddDelegate(UObject* Object, const FName FunctionFName, const int32 Offset)
		{
			if(OffsetList.Find(Offset) == INDEX_NONE)
			{
				OffsetList.Add(Offset);
				OffsetList.Sort();
			}

			FScriptDelegate Delegate;
			Delegate.BindUFunction(Object, FunctionFName);
			OffsetToDelegateMap.FindOrAdd(Offset).AddUnique(Delegate);

			if(OffsetToNextBroadcastIndexMap.Find(Offset) == nullptr)
			{
				OffsetToNextBroadcastIndexMap.Add(Offset, 0);
			}
		}

	};

	//~ Begin delegate signature templates
	// NOTE: これらはFDelegateScheduleのテンプレート引数に対する特殊化が必要

	template<typename DelegateSignature>
	int32 GetCycleOriginSequenceTimeMsByBroadcastIndex(const int32 BroadcastIndex) const
	{
		checkf(false, TEXT("Not implemented."));
		return 0;
	}

	template<typename DelegateSignature>
	int32 GetCycleIndexByBroadcastIndex(const int32 BroadcastIndex) const
	{
		checkf(false, TEXT("Not implemented."));
		return 0;
	}

	template<typename DelegateSignature>
	struct FDelegateParamType
	{
		using ParamType = void;

	};

	template<typename DelegateSignature>
	using FDelegateParamType_t = typename FDelegateParamType<DelegateSignature>::ParamType;

	template<typename DelegateSignature>
	FDelegateParamType_t<DelegateSignature> CreateDelegateParams(const int32 CycleOriginSequenceTimeMs, const int32 BroadcastIndex)
	{
		checkf(false, TEXT("Not implemented."));
		return FDelegateParamType_t<DelegateSignature>();
	}
	//~ End delegate signature templates

	template<typename Schedule>
	int32 GetNextBroadcastCycleOriginSequenceTimeMs(const Schedule& schedule) const
	{
		const int32 NextOffset = schedule.OffsetList[schedule.NextOffsetIndex];
		const int32 NextBroadcastIndex = schedule.OffsetToNextBroadcastIndexMap[NextOffset];
		if(LastCycleIndex != -1 && GetCycleIndexByBroadcastIndex<typename Schedule::DelegateSignature>(NextBroadcastIndex) > LastCycleIndex)
		{
			return TNumericLimits<int32>::Max();
		}

		return GetCycleOriginSequenceTimeMsByBroadcastIndex<typename Schedule::DelegateSignature>(NextBroadcastIndex) + NextOffset;
	}

	template<typename Schedule>
	void UpdateDelegateSchedule(Schedule& schedule, const int32 CycleOriginSequenceTimeMs)
	{
		if(schedule.OffsetList.Num() == 0)
		{
			return;
		}

		auto ShouldBroadcastNext = [&]()
		{
			return CycleOriginSequenceTimeMs >= GetNextBroadcastCycleOriginSequenceTimeMs(schedule);
		};
		
		auto UpdateOffsetIndex = [&]()
		{
			schedule.NextOffsetIndex = (schedule.NextOffsetIndex + 1) % schedule.OffsetList.Num();
		};
		
		for(; ShouldBroadcastNext(); UpdateOffsetIndex())
		{
			const int32 NextOffset = schedule.OffsetList[schedule.NextOffsetIndex];
			const int32 NextBroadcastIndex = schedule.OffsetToNextBroadcastIndexMap[NextOffset];
			
			// Broadcast delegate
			schedule.OffsetToDelegateMap[NextOffset].Broadcast(CreateDelegateParams<typename Schedule::DelegateSignature>(CycleOriginSequenceTimeMs, NextBroadcastIndex));
			schedule.OffsetToNextBroadcastIndexMap[NextOffset] = NextBroadcastIndex + 1;
		}
	}

	// Delegate schedules
	FDelegateSchedule<FOnNoteSignature> NoteDelegateSchedule;
	FDelegateSchedule<FOnBeatSignature> BeatDelegateSchedule;
	FDelegateSchedule<FOnCycleBeginSignature> CycleBeginDelegateSchedule;
	FDelegateSchedule<FOnCycleEndSignature> CycleEndDelegateSchedule;
	void ClearDelegateSchedules();
	bool CanAddDelegate() const;

	int32 CurrentSequenceTimeMs;
	void UpdateCurrentSequenceTimeMs();
	
	enum class ERhythmSequencerState
	{
		NotSetup,
		Ready,
		Playing,
		Paused,
	};
	ERhythmSequencerState CurrentState;
	void ChangeState(const ERhythmSequencerState NewState);

	UFUNCTION()
	void OnCycleEnd(const FCycleEndEventParams& Params);

	// リズムシーケンス開始から最初のサイクルの開始までの時間. ミリ秒単位.
	int32 FirstCycleStartSequenceTimeMs;

	int32 LastCycleIndex;

	// 音符のタイミングのサイクル時刻をミリ秒単位で格納する配列. サイクル時刻はサイクルの開始時刻を0とした時刻.
	TArray<int32> NoteCycleTimesMs;

	int32 SilencePlayingID;

	float BPM;

	int32 BeatsPerMeasure;

	int32 MeasuresPerCycle;
};
