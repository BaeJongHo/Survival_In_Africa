// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GameInfo.h"
#include "GameFramework/GameModeBase.h"
#include "EndingGameMode.generated.h"

UCLASS()
class SURVIVAL_IN_AFRICA_API AEndingGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AEndingGameMode();

private:
	TSubclassOf<UUserWidget> GameEndingWidgetClass;
	class UUIGameEnding* GameEndingWidget;

protected:
	class USoundWave* EndingSound;

public:
	virtual void BeginPlay();
	
};
