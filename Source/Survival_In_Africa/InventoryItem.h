// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GameInfo.h"
#include "Blueprint/UserWidget.h"
#include "InventoryItem.generated.h"

UCLASS()
class SURVIVAL_IN_AFRICA_API UInventoryItem : public UUserWidget
{
	GENERATED_BODY()

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	class UImage* BackImage;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	class UTextBlock* NameText;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	class UTextBlock* CountText;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	class UImage* IconImage;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	class UUIItemDescription* DescriptionText;

	int32 Index;
	int32 ItemCount;

protected:
	virtual void NativeConstruct();
	virtual void NativeTick(const FGeometry& MyGeometry, float InDeltaTime);

public:
	void SetItemIndex(int32 idx)
	{
		Index = idx;
	}

	void SetItemCount(int32 Count);
	void SetItemName(const FString& strName);
	void SetIconTexture(const FString& strPath);
	void SetIconTexture(UTexture2D* pTex);
	void SetItemDescription(const FString& strDescription);

public:
	UFUNCTION(BlueprintCallable)
	void SetData(class UInventoryItemData* Data);
};
