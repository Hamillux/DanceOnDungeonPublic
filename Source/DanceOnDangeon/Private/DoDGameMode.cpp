// Fill out your copyright notice in the Description page of Project Settings.


#include "DoDGameMode.h"

void ADoDGameMode::SetMainGamePart(const EDoDMainGamePart NewMainGamePart)
{
    MainGamePart = NewMainGamePart;
    OnMainGamePartChanged.Broadcast(NewMainGamePart); 
}

EDoDMainGamePart ADoDGameMode::GetMainGamePart() const
{
    return MainGamePart;
}
