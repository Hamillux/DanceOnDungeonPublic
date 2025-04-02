// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "AkInclude.h"
#include "AkGameplayTypes.h"
#include "WwiseUnrealDefines.h"
#include "AkSoundEngineBPFunctionLibrary.generated.h"

class UAkComponent;

/** WwiseのAkSoundEngineにアクセスするためのBlueprintFunctionLibrary
 * 
 */
UCLASS()
class UAkSoundEngineBPFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="AudioKinetic|SoundEngine")
	static int32 GetSourcePlayPosition(int32 PlayingID);

	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category="AudioKinetic|SoundEngine")
	static void SeekOnPlayingID(UAkComponent* GameObjectAkComponent, int32 MilliSeconds, int32 PlayingID);

	UFUNCTION(BlueprintPure, Category="AudioKinetic|SoundEngine")
	static int32 GetAkInvalidPlayingID();

	UFUNCTION(BlueprintCallable, BlueprintCosmetic, Category = "AudioKinetic|SoundEngine", meta=(AdvancedDisplay = "2"))
	static void ExecuteActionOnPlayingID(
		const AkActionOnEventType ActionType,
		const int32 PlayingID,
		const int32 TransitionDuration = 0,
		const EAkCurveInterpolation FadeCurve = EAkCurveInterpolation::Linear	
	);

};
