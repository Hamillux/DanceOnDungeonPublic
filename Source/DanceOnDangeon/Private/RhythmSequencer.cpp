#include "RhythmSequencer.h"
#include "AkSoundEngineBPFunctionLibrary.h"
#include "RhythmDataAsset.h"
#include "RhythmSequencerObserverInterface.h"
#include "AkGamePlayStatics.h"
#include "AkComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/GameplayStatics.h"

namespace
{
    // AkCallbackTypeからEAkCallbackTypeに変換する
    // NOTE: AkCallbackTypes.hのAkCallbackHelpersにある同名の関数と同じ操作.
    int32 GetBlueprintCallbackTypeFromAkCallbackType(AkCallbackType CallbackType)
    {
        uint32 BitIndex = 0;
        uint32 CbType = (uint32)CallbackType >> 1;
        while (CbType != 0)
        {
            CbType >>= 1;
            BitIndex++;
        }
        return BitIndex;
    }
}

//~ Begin specializations for FOnNoteSignature
template<>
struct ARhythmSequencer::FDelegateParamType<ARhythmSequencer::FOnNoteSignature> { using ParamType = FNoteEventParams; };

template<>
int32 ARhythmSequencer::GetCycleOriginSequenceTimeMsByBroadcastIndex<ARhythmSequencer::FOnNoteSignature>(const int32 BroadcastIndex) const
{
    const int32 NoteIndex = BroadcastIndex;
    return GetCycleOriginSequenceTimeMsByNoteIndex(NoteIndex);
}

template<>
int32 ARhythmSequencer::GetCycleIndexByBroadcastIndex<ARhythmSequencer::FOnNoteSignature>(const int32 BroadcastIndex) const
{
    const int32 NoteIndex = BroadcastIndex;
    return GetCycleIndexByNoteIndex(NoteIndex);
}

template<>
ARhythmSequencer::FDelegateParamType_t<ARhythmSequencer::FOnNoteSignature> ARhythmSequencer::CreateDelegateParams<ARhythmSequencer::FOnNoteSignature>(const int32 CycleOriginSequenceTimeMs, const int32 BroadcastIndex)
{
    const int32 NoteIndexWithInCycle = BroadcastIndex % GetNotesPerCycle();
    const int32 CycleIndex = BroadcastIndex / GetNotesPerCycle();

    FDelegateParamType_t<FOnNoteSignature> Params;
    Params.NoteIndexWithInCycle = NoteIndexWithInCycle;
    Params.CycleIndex = CycleIndex;
    Params.TimeErrorMs = CycleOriginSequenceTimeMs - GetCycleOriginSequenceTimeMsByBroadcastIndex<FOnNoteSignature>(BroadcastIndex);

    return Params;
}
//~ End specializations for FOnNoteSignature

//~ Begin specializations for FOnBeatSignature
template<>
struct ARhythmSequencer::FDelegateParamType<ARhythmSequencer::FOnBeatSignature> { using ParamType = FBeatEventParams; };

template<>
int32 ARhythmSequencer::GetCycleOriginSequenceTimeMsByBroadcastIndex<ARhythmSequencer::FOnBeatSignature>(const int32 BroadcastIndex) const
{
    const int32 BeatIndex = BroadcastIndex;
    return GetCycleOriginSequenceTimeMsByBeatIndex(BeatIndex);
}

template<>
int32 ARhythmSequencer::GetCycleIndexByBroadcastIndex<ARhythmSequencer::FOnBeatSignature>(const int32 BroadcastIndex) const
{
    const int32 BeatIndex = BroadcastIndex;
    return GetCycleIndexByBeatIndex(BeatIndex);
}

template<>
ARhythmSequencer::FDelegateParamType_t<ARhythmSequencer::FOnBeatSignature> ARhythmSequencer::CreateDelegateParams<ARhythmSequencer::FOnBeatSignature>(const int32 CycleOriginSequenceTimeMs, const int32 BroadcastIndex)
{
    const int32 BeatIndexWithInCycle = BroadcastIndex % GetBeatsPerCycle();
    const int32 CycleIndex = BroadcastIndex / GetBeatsPerCycle();

    FDelegateParamType_t<FOnBeatSignature> Params;
    Params.BeatIndexWithInCycle = BeatIndexWithInCycle;
    Params.CycleIndex = CycleIndex;
    Params.TimeErrorMs = CycleOriginSequenceTimeMs - GetCycleOriginSequenceTimeMsByBroadcastIndex<FOnBeatSignature>(BroadcastIndex);

    return Params;
}
//~ End specializations for FOnBeatSignature

//~ Begin specializations for FOnCycleBeginSignature
template<>
struct ARhythmSequencer::FDelegateParamType<ARhythmSequencer::FOnCycleBeginSignature> { using ParamType = FCycleBeginEventParams; };

template<>
int32 ARhythmSequencer::GetCycleOriginSequenceTimeMsByBroadcastIndex<ARhythmSequencer::FOnCycleBeginSignature>(const int32 BroadcastIndex) const
{
    const int32 CycleIndex = BroadcastIndex;
    return GetCycleStartSequenceTimeMs(CycleIndex) - FirstCycleStartSequenceTimeMs;
}

template<>
int32 ARhythmSequencer::GetCycleIndexByBroadcastIndex<ARhythmSequencer::FOnCycleBeginSignature>(const int32 BroadcastIndex) const
{
    return BroadcastIndex;
}

template<>
ARhythmSequencer::FDelegateParamType_t<ARhythmSequencer::FOnCycleBeginSignature> ARhythmSequencer::CreateDelegateParams<ARhythmSequencer::FOnCycleBeginSignature>(const int32 CycleOriginSequenceTimeMs, const int32 BroadcastIndex)
{
    const int32 CycleIndex = BroadcastIndex;

    FDelegateParamType_t<FOnCycleBeginSignature> Params;
    Params.CycleIndex = CycleIndex;
    Params.TimeErrorMs = CycleOriginSequenceTimeMs - GetCycleOriginSequenceTimeMsByBroadcastIndex<FOnCycleBeginSignature>(BroadcastIndex);

    return Params;
}
//~ End specializations for FOnCycleBeginSignature

//~ Begin specializations for FOnCycleEndSignature
template<>
struct ARhythmSequencer::FDelegateParamType<ARhythmSequencer::FOnCycleEndSignature> { using ParamType = FCycleEndEventParams; };

template<>
int32 ARhythmSequencer::GetCycleOriginSequenceTimeMsByBroadcastIndex<ARhythmSequencer::FOnCycleEndSignature>(const int32 BroadcastIndex) const
{
    const int32 CycleIndex = BroadcastIndex;
    return GetCycleEndSequenceTimeMs(CycleIndex) - FirstCycleStartSequenceTimeMs;
}

template<>
int32 ARhythmSequencer::GetCycleIndexByBroadcastIndex<ARhythmSequencer::FOnCycleEndSignature>(const int32 BroadcastIndex) const
{
    return BroadcastIndex;
}

template<>
ARhythmSequencer::FDelegateParamType_t<ARhythmSequencer::FOnCycleEndSignature> ARhythmSequencer::CreateDelegateParams<ARhythmSequencer::FOnCycleEndSignature>(const int32 CycleOriginSequenceTimeMs, const int32 BroadcastIndex)
{
    const int32 CycleIndex = BroadcastIndex;

    FDelegateParamType_t<FOnCycleEndSignature> Params;
    Params.CycleIndex = CycleIndex;
    Params.TimeErrorMs = CycleOriginSequenceTimeMs - GetCycleOriginSequenceTimeMsByBroadcastIndex<FOnCycleEndSignature>(BroadcastIndex);

    return Params;
}
//~ End specializations for FOnCycleEndSignature


ARhythmSequencer::ARhythmSequencer()
{
    PrimaryActorTick.bCanEverTick = true;

    CurrentState = ERhythmSequencerState::NotSetup;
    CurrentSequenceTimeMs = 0;
    FirstCycleStartSequenceTimeMs = 0;
    BPM = 120.0f;
    SilencePlayingID = AK_INVALID_PLAYING_ID;
    BeatsPerMeasure = 4;
    MeasuresPerCycle = 1;

    // NOTE: WwiseのPostEventの第2引数に渡すアクターには, おそらくルートコンポーネントが必要
    RootComponent = CreateDefaultSubobject<USceneComponent>("Root");
}

void ARhythmSequencer::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    Update();
}

void ARhythmSequencer::SetupRhythmSequence(const FRhythmSequencerSetupParams& SetupParams)
{   
    if(CurrentState == ERhythmSequencerState::Playing || CurrentState == ERhythmSequencerState::Paused)
    {
        UE_LOG(LogDanceOnDangeon, Warning, TEXT("[ARhythmSequencer::SetupRhythmSequence]Sequence is already playing or paused."));
        return;
    }

    BPM = SetupParams.BPM;
    FirstCycleStartSequenceTimeMs = SetupParams.FirstCycleStartSequenceTimeMs;
    LastCycleIndex = SetupParams.LastCycleIndex;

    URhythmDataAsset* RhythmData = SetupParams.RhythmDataAsset;
    RhythmData->GetNoteTimeMsList(SetupParams.BPM, NoteCycleTimesMs);
    BeatsPerMeasure = RhythmData->GetBeatsPerMeasure();
    MeasuresPerCycle = RhythmData->GetRequiredMeasures();

    ChangeState(ERhythmSequencerState::Ready);

    TArray<AActor*> RhythmSequencerObservers;
    UGameplayStatics::GetAllActorsWithInterface(this, URhythmSequencerObserverInterface::StaticClass(), RhythmSequencerObservers);
    for(AActor* Observer : RhythmSequencerObservers)
    {
        IRhythmSequencerObserverInterface* ObserverInterface = Cast<IRhythmSequencerObserverInterface>(Observer);
        ObserverInterface->Execute_OnRhythmSequenceSetup(Observer, this);
    }
}

void ARhythmSequencer::BeginRhythmSequence(UAkAudioEvent* AkEventSilence)
{
    if(CurrentState == ERhythmSequencerState::Playing)
    {
        UE_LOG(LogDanceOnDangeon, Warning, TEXT("[ARhythmSequencer::BeginRhythmSequence]Sequence is already playing."));
        return;
    }

    if(CurrentState == ERhythmSequencerState::NotSetup)
    {
        UE_LOG(LogDanceOnDangeon, Warning, TEXT("[ARhythmSequencer::BeginRhythmSequence]Sequence is not set up. Call SetupRhythmSequence before BeginRhythmSequence."));
        return;
    }

    CurrentSequenceTimeMs = 0;
    
    const int32 CallbackMask = GetBlueprintCallbackTypeFromAkCallbackType(AkCallbackType::AK_EnableGetSourcePlayPosition);
    SilencePlayingID = UAkGameplayStatics::PostEvent(AkEventSilence, this, 1<<CallbackMask, FOnAkPostEventCallback(), true);


    const int32 MaxOffset = CycleEndDelegateSchedule.OffsetList.Max();
    CycleEndDelegateSchedule.AddDelegate(this, "OnCycleEnd", MaxOffset + 1);

    NoteDelegateSchedule.OnBeginRhythmSequence();
    BeatDelegateSchedule.OnBeginRhythmSequence();
    CycleBeginDelegateSchedule.OnBeginRhythmSequence();
    CycleEndDelegateSchedule.OnBeginRhythmSequence();

    ChangeState(ERhythmSequencerState::Playing);
}

void ARhythmSequencer::EndRhythmSequence()
{
    if(CurrentState != ERhythmSequencerState::Playing && CurrentState != ERhythmSequencerState::Paused)
    {
        UE_LOG(LogDanceOnDangeon, Warning, TEXT("[ARhythmSequencer::EndRhythmSequence]Sequence is not playing or paused."));
        return;
    }

    ChangeState(ERhythmSequencerState::NotSetup);
    OnEndRhythmSequence.Broadcast();
}

void ARhythmSequencer::Update()
{
    if(CurrentState != ERhythmSequencerState::Playing)
    {
        return;
    }

    UpdateCurrentSequenceTimeMs();
    const int32 CycleOriginSequenceTime = GetCycleOriginSequenceTimeMs();

    UpdateDelegateSchedule(CycleEndDelegateSchedule, CycleOriginSequenceTime);
    UpdateDelegateSchedule(CycleBeginDelegateSchedule, CycleOriginSequenceTime);
    UpdateDelegateSchedule(BeatDelegateSchedule, CycleOriginSequenceTime);
    UpdateDelegateSchedule(NoteDelegateSchedule, CycleOriginSequenceTime);
}

void ARhythmSequencer::Pause()
{
    if(CurrentState != ERhythmSequencerState::Playing)
    {
        UE_LOG(LogDanceOnDangeon, Warning, TEXT("[ARhythmSequencer::Pause]Sequence is not playing."));
        return;
    }

    ChangeState(ERhythmSequencerState::Paused);
}

void ARhythmSequencer::Resume()
{
    if(CurrentState != ERhythmSequencerState::Paused)
    {
        UE_LOG(LogDanceOnDangeon, Warning, TEXT("[ARhythmSequencer::Resume]Sequence is not paused."));
        return;
    }

    ChangeState(ERhythmSequencerState::Playing);
}

bool ARhythmSequencer::IsPlaying() const
{
    return CurrentState == ERhythmSequencerState::Playing;
}

int32 ARhythmSequencer::GetSequenceTimeMs() const
{
    return CurrentSequenceTimeMs;
}

int32 ARhythmSequencer::GetCycleOriginSequenceTimeMs() const
{
    return GetSequenceTimeMs() - FirstCycleStartSequenceTimeMs;
}

void ARhythmSequencer::AddNoteDelegate( UObject* Object, const FString& FunctionName, const int32 Offset )
{
    if(!CanAddDelegate())
    {
        UE_LOG(LogDanceOnDangeon, Warning, TEXT("Delegate cannot be added."));
        return;
    }

    const FName FunctionFName(*FunctionName);
    NoteDelegateSchedule.AddDelegate(Object, FunctionFName, Offset);
}

int32 ARhythmSequencer::GetNextNoteDelegateTimeMs() const
{
    if(NoteDelegateSchedule.OffsetList.Num() == 0)
    {
        return TNumericLimits<int32>::Max();
    }

    return GetNextBroadcastCycleOriginSequenceTimeMs(NoteDelegateSchedule);
}

int32 ARhythmSequencer::GetNextBeatDelegateTimeMs() const
{
    if(BeatDelegateSchedule.OffsetList.Num() == 0)
    {
        return TNumericLimits<int32>::Max();
    }
    
    return GetNextBroadcastCycleOriginSequenceTimeMs(BeatDelegateSchedule);
}

int32 ARhythmSequencer::GetNextCycleBeginDelegateTimeMs() const
{
    if(CycleBeginDelegateSchedule.OffsetList.Num() == 0)
    {
        return TNumericLimits<int32>::Max();
    }
    
    return GetNextBroadcastCycleOriginSequenceTimeMs(CycleBeginDelegateSchedule);
}

int32 ARhythmSequencer::GetNextCycleEndDelegateTimeMs() const
{
    if(CycleEndDelegateSchedule.OffsetList.Num() == 0)
    {
        return TNumericLimits<int32>::Max();
    }
    
    return GetNextBroadcastCycleOriginSequenceTimeMs(CycleEndDelegateSchedule);
}

void ARhythmSequencer::AddBeatDelegate(UObject *Object, const FString &FunctionName, const int32 Offset)
{
    if(!CanAddDelegate())
    {
        UE_LOG(LogDanceOnDangeon, Warning, TEXT("Delegate cannot be added."));
        return;
    }

    const FName FunctionFName(*FunctionName);
    BeatDelegateSchedule.AddDelegate(Object, FunctionFName, Offset);
}

void ARhythmSequencer::AddCycleBeginDelegate(UObject *Object, const FString &FunctionName, const int32 Offset)
{
    if(!CanAddDelegate())
    {
        UE_LOG(LogDanceOnDangeon, Warning, TEXT("Delegate cannot be added."));
        return;
    }

    const FName FunctionFName(*FunctionName);
    CycleBeginDelegateSchedule.AddDelegate(Object, FunctionFName, Offset);
}

void ARhythmSequencer::AddCycleEndDelegate(UObject *Object, const FString &FunctionName, const int32 Offset)
{
    if(!CanAddDelegate())
    {
        UE_LOG(LogDanceOnDangeon, Warning, TEXT("Delegate cannot be added."));
        return;
    }

    const FName FunctionFName(*FunctionName);
    CycleEndDelegateSchedule.AddDelegate(Object, FunctionFName, Offset);
}

int32 ARhythmSequencer::GetBeatsPerCycle() const
{
    return BeatsPerMeasure * MeasuresPerCycle;
}

int32 ARhythmSequencer::GetNotesPerCycle() const
{
    if(NoteCycleTimesMs.Num() == 0)
    {
        return -1;
    }

    return NoteCycleTimesMs.Num();
}

int32 ARhythmSequencer::GetCycleDurationMs() const
{
    const int32 ReturnValue = 
        UKismetMathLibrary::FFloor((60000.0f / BPM) * BeatsPerMeasure * MeasuresPerCycle);
    return ReturnValue;
}

int32 ARhythmSequencer::GetCycleStartSequenceTimeMs(const int32 CycleIndex) const
{
    return FirstCycleStartSequenceTimeMs + GetCycleDurationMs() * CycleIndex;
}

int32 ARhythmSequencer::GetCycleEndSequenceTimeMs(const int32 CycleIndex) const
{
    return GetCycleStartSequenceTimeMs(CycleIndex + 1);
}

void ARhythmSequencer::ClearDelegateSchedules()
{
    NoteDelegateSchedule.Clear();
    BeatDelegateSchedule.Clear();
    CycleBeginDelegateSchedule.Clear();
    CycleEndDelegateSchedule.Clear();
}

bool ARhythmSequencer::CanAddDelegate() const
{
    if(CurrentState == ERhythmSequencerState::Ready)
    {
        return true;
    }

    return false;
}

void ARhythmSequencer::UpdateCurrentSequenceTimeMs()
{
    if(CurrentState != ERhythmSequencerState::Playing)
    {
        return;
    }

    CurrentSequenceTimeMs = UAkSoundEngineBPFunctionLibrary::GetSourcePlayPosition(SilencePlayingID);
}

void ARhythmSequencer::ChangeState(const ERhythmSequencerState NewState)
{
    // Leave last state
    switch(CurrentState)
    {
        case ERhythmSequencerState::Paused:
            UAkSoundEngineBPFunctionLibrary::ExecuteActionOnPlayingID(AkActionOnEventType::Resume, SilencePlayingID);
            break;
        default:
            break;
    }

    CurrentState = NewState;

    // Enter new state
    switch(NewState)
    {
        case ERhythmSequencerState::Paused:
            UAkSoundEngineBPFunctionLibrary::ExecuteActionOnPlayingID(AkActionOnEventType::Pause, SilencePlayingID);
            break;
        default:
            break;
    }
}

void ARhythmSequencer::OnCycleEnd(const FCycleEndEventParams &Params)
{
    if(LastCycleIndex != -1 && Params.CycleIndex == LastCycleIndex)
    {
        EndRhythmSequence();
    }
}

int32 ARhythmSequencer::GetCycleOriginSequenceTimeMsByBeatIndex(const int32 BeatIndex) const
{
    return UKismetMathLibrary::FFloor(BeatIndex * (60000.0f / BPM));
}

int32 ARhythmSequencer::GetCycleIndexByBeatIndex(const int32 BeatIndex) const
{
    return BeatIndex / GetBeatsPerCycle();
}

int32 ARhythmSequencer::GetCycleOriginSequenceTimeMsByNoteIndex(const int32 NoteIndex) const
{
    if(NoteCycleTimesMs.Num() == 0)
    {
        return -1;
    }

    const int32 CycleIndex = NoteIndex / GetNotesPerCycle();
    const int32 NoteIndexWithInCycle = NoteIndex % GetNotesPerCycle();
    return GetCycleDurationMs() * CycleIndex + NoteCycleTimesMs[NoteIndexWithInCycle];
}

int32 ARhythmSequencer::GetCycleIndexByNoteIndex(const int32 NoteIndex) const
{
    return NoteIndex / GetNotesPerCycle();
}

float ARhythmSequencer::GetBeatDurationMs() const
{
    return 60000.0f / BPM;
}

int32 ARhythmSequencer::GetBeatsPerMeasure() const
{
    return BeatsPerMeasure;
}

int32 ARhythmSequencer::GetMeasuresPerCycle() const
{
    return MeasuresPerCycle;
}
