// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GameInfo.h"
#include "Blueprint/UserWidget.h"
#include "RecipeItem.generated.h"

UCLASS()
class SURVIVAL_IN_AFRICA_API URecipeItem : public UUserWidget
{
	GENERATED_BODY()

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	class UImage* BackImage;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	class UTextBlock* NameText;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	class UImage* IconImage;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	class UUIRecipeDescription* DescriptionText;

	int32 Index;

protected:
	virtual void NativeConstruct();
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime);

public:
	void SetItemIndex(int32 idx)
	{
		Index = idx;
	}

	void SetItemName(const FString& strName);
	void SetIconTexture(const FString& strPath);
	void SetIconTexture(UTexture2D* pTex);
	void SetItemDescription(const FString& strDescription);

public:
	UFUNCTION(BlueprintCallable)
	void SetData(class URecipeItemData* Data);
};
