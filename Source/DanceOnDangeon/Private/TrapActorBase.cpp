#include "TrapActorBase.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/KismetStringLibrary.h"
#include "DanceOnDangeonParams.h"

// Sets default values
ATrapActorBase::ATrapActorBase()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

void ATrapActorBase::SetTrapPosition(const int32 Position)
{
	TrapPosition = Position;
}