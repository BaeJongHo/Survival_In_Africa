// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GameInfo.h"
#include "Blueprint/UserWidget.h"
#include "UISurvivorStatWindow.generated.h"

UCLASS()
class SURVIVAL_IN_AFRICA_API UUISurvivorStatWindow : public UUserWidget
{
	GENERATED_BODY()

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	class UTextBlock* AttackPower;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	class UTextBlock* ArmorPower;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	class UTextBlock* MoistureReduction;

protected:
	virtual void NativeConstruct();
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime);
	
public:
	void SetAttackPower(const FString& strName);
	void SetArmorPower(const FString& strName);
	void SetMoistureReduction(const FString& strName);

public:
	void VisibleStat(ESlateVisibility eVisibility);
};
