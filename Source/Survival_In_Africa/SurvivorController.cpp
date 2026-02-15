// Fill out your copyright notice in the Description page of Project Settings.


#include "SurvivorController.h"
#include "Blueprint/UserWidget.h"

ASurvivorController::ASurvivorController()
{
	bShowMouseCursor = true;

}

void ASurvivorController::SetInputModeGameAndUI()
{
	FInputModeGameAndUI	inputMode;
	SetInputMode(inputMode);
	bShowMouseCursor = true;
}

void ASurvivorController::SetInputModeGameOnly()
{
	FInputModeGameOnly	inputMode;
	SetInputMode(inputMode);
	bShowMouseCursor = false;
}
