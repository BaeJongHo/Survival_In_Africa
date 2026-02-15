// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GameInfo.h"
#include "GameFramework/PlayerController.h"
#include "SurvivorController.generated.h"

UCLASS()
class SURVIVAL_IN_AFRICA_API ASurvivorController : public APlayerController
{
	GENERATED_BODY()

public:
	ASurvivorController();
	
public:
	void SetInputModeGameAndUI();
	void SetInputModeGameOnly();
};
