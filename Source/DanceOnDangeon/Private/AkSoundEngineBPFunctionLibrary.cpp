#include "AkSoundEngineBPFunctionLibrary.h"
#include "Wwise/API/WwiseSoundEngineAPI.h"
#include "AkComponent.h"

int32 UAkSoundEngineBPFunctionLibrary::GetSourcePlayPosition(int32 PlayingID)
{
    AkTimeMs Position = 0;
	auto* SoundEngine = IWwiseSoundEngineAPI::Get();

	if(!SoundEngine)
	{
		return 0;
	}
	
	auto Result = SoundEngine->GetSourcePlayPosition((AkPlayingID)PlayingID, &Position);
	return (int32)Position;
}

void UAkSoundEngineBPFunctionLibrary::SeekOnPlayingID(UAkComponent *GameObjectAkComponent, int32 MilliSeconds, int32 PlayingID)
{
    if(auto* SoundEngine = IWwiseSoundEngineAPI::Get())
	{
		AkUniqueID EventID = SoundEngine->Query->GetEventIDFromPlayingID((AkPlayingID)PlayingID);
		AkGameObjectID GameObjectID = GameObjectAkComponent->GetAkGameObjectID();
		AKRESULT Result = SoundEngine->SeekOnEvent(EventID, GameObjectID, (AkTimeMs)MilliSeconds, false, (AkPlayingID)PlayingID);
		UE_LOG(LogTemp, Warning, TEXT("SeekOnEvent -> %d"), (int32)Result);
	} 
}

int32 UAkSoundEngineBPFunctionLibrary::GetAkInvalidPlayingID()
{
    return AK_INVALID_PLAYING_ID;
}

void UAkSoundEngineBPFunctionLibrary::ExecuteActionOnPlayingID(const AkActionOnEventType ActionType, const int32 PlayingID, const int32 TransitionDuration, const EAkCurveInterpolation FadeCurve)
{
    if(auto SoundEngine = IWwiseSoundEngineAPI::Get())
	{
		SoundEngine->ExecuteActionOnPlayingID(
			static_cast<AK::SoundEngine::AkActionOnEventType>(ActionType),
			PlayingID,
			TransitionDuration,
			static_cast<AkCurveInterpolation>(FadeCurve)
		);
	}
}
