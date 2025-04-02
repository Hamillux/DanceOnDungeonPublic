// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DanceOnDangeonCore.h"
#include "DanceOnDungeonTypes.generated.h"

UENUM(BlueprintType)
enum class ETimeSignature : uint8
{
	TS3_4 = 0	UMETA(DisplayName="3/4"),
	TS4_4 = 1	UMETA(DisplayName="4/4"),
};

UENUM(BlueprintType)
enum class EDoDMainGamePart : uint8
{
	None = 0,
	PlayerEntry = 1,
	TrapObservation = 2,
	BuildUp = 3,
	Drop = 4,
};

UENUM(BlueprintType)
enum class EJudgeType : uint8
{
	None = 0,
	Perfect = 1,
	Great = 2,
	Good = 3,
	Bad = 4,
	Miss = 5,
};

UENUM(BlueprintType)
enum class EJudgeTiming : uint8
{
	Just = 0,
	Fast = 1,
	Slow = 2,
};

UENUM(BlueprintType)
enum class EInputDirection : uint8
{
	Right = 0	UMETA(DisplayName="R"),
	Left = 1	UMETA(DisplayName="L"),
	Up = 2		UMETA(DisplayName="Up"),
	Down = 3	UMETA(DisplayName="Dn"),
};

UENUM(BlueprintType)
enum class EOffsetType : uint8
{
	TrapSFX,
	TrapAction,
	Input,
};

USTRUCT(BlueprintType)
struct FRhythmicSymbol
{
    GENERATED_BODY()
public:
    float GetSymbolDuration(const float BPM) const;

    UPROPERTY(EditAnywhere, meta = (ToolTip="付点を除いた音符/休符の長さ. 1/N", ClampMin="1", ClampMax="64"))
    uint8 N = 1;

    UPROPERTY(EditAnywhere, meta = (ToolTip = "付点の有無"))
    bool bDotted = false;

    UPROPERTY(EditAnywhere, meta = (ToolTip = "休符か否か"))
    bool bIsRest = false;
};

class ATrapActorBase;

USTRUCT(BlueprintType)
struct FTrapSpawnInfo
{
	GENERATED_BODY()
public:
	UPROPERTY(BlueprintReadWrite)
	TArray<EInputDirection> InputDirectionList;

	UPROPERTY(BlueprintReadWrite)
	TSubclassOf<ATrapActorBase> FloorTrapClass;

	UPROPERTY(BlueprintReadWrite)
	TSubclassOf<ATrapActorBase> ArrowTrapClass;

	UPROPERTY(BlueprintReadWrite)
	TSubclassOf<ATrapActorBase> PendulumTrapClass;

	UPROPERTY(BlueprintReadWrite)
	FVector PlayerStartLocation;

	UPROPERTY(BlueprintReadWrite)
	FRotator TrapRotation;

	UPROPERTY(BlueprintReadWrite)
	FVector RightDirection;

	UPROPERTY(BlueprintReadWrite)
	float TrapSpacing;

	UPROPERTY(BlueprintReadWrite)
	FInt32Range TrapPositionRange;
};