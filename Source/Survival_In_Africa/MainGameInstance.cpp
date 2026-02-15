// Fill out your copyright notice in the Description page of Project Settings.

#include "MainGameInstance.h"

UMainGameInstance::UMainGameInstance()
{
	static ConstructorHelpers::FObjectFinder<UDataTable> AnimalInfoAsset(TEXT("DataTable'/Game/Animal/AnimalInfoTable.AnimalInfoTable'"));

	if (AnimalInfoAsset.Succeeded())
		AnimalInfoTable = AnimalInfoAsset.Object;

	static ConstructorHelpers::FObjectFinder<UDataTable> AnimalItemInfoAsset(TEXT("DataTable'/Game/Item/AnimalItemTable.AnimalItemTable'"));

	if (AnimalItemInfoAsset.Succeeded())
		AnimalItemInfoTable = AnimalItemInfoAsset.Object;

	static ConstructorHelpers::FObjectFinder<UDataTable> SurvivorInfoAsset(TEXT("DataTable'/Game/Player/SurvivorInfoTable.SurvivorInfoTable'"));

	if (SurvivorInfoAsset.Succeeded())
		SurvivorInfoTable = SurvivorInfoAsset.Object;

	static ConstructorHelpers::FObjectFinder<UDataTable> TotalItemInfoAsset(TEXT("DataTable'/Game/Item/TotalItemTable.TotalItemTable'"));

	if (TotalItemInfoAsset.Succeeded())
		TotalItemInfoTable = TotalItemInfoAsset.Object;

	bContinueGame = false;
}

UMainGameInstance::~UMainGameInstance()
{

}

void UMainGameInstance::Init()
{
	Super::Init();
}

const FAnimalInfo* UMainGameInstance::FindAnimalInfo(const FName& key) const
{
	if (!IsValid(AnimalInfoTable))
		return nullptr;

	return AnimalInfoTable->FindRow<FAnimalInfo>(key, TEXT(""));
}

const FAnimalItemInfo* UMainGameInstance::FindAnimalItemInfo(const FName& key) const
{
	if (!IsValid(AnimalItemInfoTable))
		return nullptr;

	return AnimalItemInfoTable->FindRow<FAnimalItemInfo>(key, TEXT(""));
}

const FSurvivorInfo* UMainGameInstance::FindSurvivorInfo(const FName& key) const
{
	if (!IsValid(SurvivorInfoTable))
		return nullptr;

	return SurvivorInfoTable->FindRow<FSurvivorInfo>(key, TEXT(""));
}

const FTotalItemInfo* UMainGameInstance::FindTotalItemInfo(const FName& key) const
{
	if (!IsValid(TotalItemInfoTable))
		return nullptr;

	return TotalItemInfoTable->FindRow<FTotalItemInfo>(key, TEXT(""));
}
