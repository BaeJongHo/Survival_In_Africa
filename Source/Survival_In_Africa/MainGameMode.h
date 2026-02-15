// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GameInfo.h"
#include "UISurvivorState.h"
#include "Inventory.h"
#include "GameFramework/GameModeBase.h"
#include "MainGameMode.generated.h"

UCLASS()
class SURVIVAL_IN_AFRICA_API AMainGameMode : public AGameModeBase
{
	GENERATED_BODY()
	
public:
	AMainGameMode();

protected:
	TSubclassOf<UUserWidget> SurvivorStateWidgetClass;
	UUISurvivorState* SurvivorStateWidget;

protected:
	class UAudioComponent* AudioComponent;
	class USoundCue* MainMusicCue;

protected:
	virtual void BeginPlay() override;

public:
	UUISurvivorState* GetSurvivorStateWidget() const
	{
		return SurvivorStateWidget;
	}
};
