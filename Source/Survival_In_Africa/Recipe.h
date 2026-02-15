// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GameInfo.h"
#include "Components/ListView.h"
#include "Blueprint/UserWidget.h"
#include "Recipe.generated.h"

UCLASS()
class SURVIVAL_IN_AFRICA_API URecipe : public UUserWidget
{
	GENERATED_BODY()

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	UListView* List;

protected:
	virtual void NativeConstruct();
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime);

public:
	void InitList();
	void VisibleRecipe(ESlateVisibility eVisibility);

public:
	UListView* GetList()
	{
		return List;
	}

public:
	UFUNCTION(BlueprintCallable)
	void ItemClick(UObject* obj);
};
