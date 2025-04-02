// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DanceOnDangeonCore.h"
#include "GameFramework/Actor.h"
#include "DanceOnDungeonTypes.h"
#include "TrapActorBase.generated.h"

UCLASS()
class DANCEONDANGEON_API ATrapActorBase : public AActor
{
	GENERATED_BODY()
	
public:	
	ATrapActorBase();

	UFUNCTION(BlueprintCallable, Category="Trap Actor")
	void SetTrapPosition(const int32 Position);

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	class UDanceOnDangeonParams* DoDParams;

	UPROPERTY(BlueprintReadWrite, VisibleAnywhere)
	int32 TrapPosition;
};
