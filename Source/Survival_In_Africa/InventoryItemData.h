// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GameInfo.h"
#include "UObject/NoExportTypes.h"
#include "InventoryItemData.generated.h"

UCLASS(Blueprintable, BlueprintType)
class SURVIVAL_IN_AFRICA_API UInventoryItemData : public UObject
{
	GENERATED_BODY()
	
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Meta = (AllowPrivateAccess = "true"))
	int32 Index;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Meta = (AllowPrivateAccess = "true"))
	int32 ItemNumber;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Meta = (AllowPrivateAccess = "true"))
	int32 ItemCount;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Meta = (AllowPrivateAccess = "true"))
	FString strName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Meta = (AllowPrivateAccess = "true"))
	UTexture2D* IconTexture;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Meta = (AllowPrivateAccess = "true"))
	FString ItemDescription;

public:
	int32 GetItemIndex() const
	{
		return Index;
	}

	int32 GetItemNumber() const
	{
		return ItemNumber;
	}

	int32 GetItemCount() const
	{
		return ItemCount;
	}

	FString GetItemName() const
	{
		return strName;
	}

	UTexture2D* GetIconTexture() const
	{
		return IconTexture;
	}

	FString GetItemDescription() const
	{
		return ItemDescription;
	}

public:
	void SetItemIndex(int32 idx)
	{
		Index = idx;
	}

	void SetItemCount(int32 Count)
	{
		ItemCount = Count;
	}

	void SetItemName(const FString& Name)
	{
		strName = Name;
	}

	void SetIconTexture(const FString& strPath)
	{
		IconTexture =  LoadObject<UTexture2D>(nullptr, *strPath);
	}

	void SetIconTexture(UTexture2D* pTex)
	{
		IconTexture = pTex;
	}

	void SetItemDescription(const FString& Description)
	{
		ItemDescription = Description;
	}

};
