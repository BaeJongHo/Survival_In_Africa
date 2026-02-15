// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GameInfo.h"
#include "GameFramework/SaveGame.h"
#include "SaveSurvivorState.generated.h"

UCLASS()
class SURVIVAL_IN_AFRICA_API USaveSurvivorState : public USaveGame
{
	GENERATED_BODY()

public:
	USaveSurvivorState();
	
public:
	// 저장된 게임이 있는지 확인하는 bool 변수
	UPROPERTY(VisibleAnywhere, Category = Basic)
	bool SaveGameExist;

	// 플레이어의 능력치
	UPROPERTY(VisibleAnywhere, Category = Basic)
	int32 HP;

	UPROPERTY(VisibleAnywhere, Category = Basic)
	int32 Moisture;

	UPROPERTY(VisibleAnywhere, Category = Basic)
	float MoistureMax;

	UPROPERTY(VisibleAnywhere, Category = Basic)
	int32 ArrowNumMax;

	UPROPERTY(VisibleAnywhere, Category = Basic)
	float Armor;

	UPROPERTY(VisibleAnywhere, Category = Basic)
	float Attack;

	UPROPERTY(VisibleAnywhere, Category = Basic)
	FVector SurvivorLocation;

	// 인벤토리 아이템
	UPROPERTY(VisibleAnywhere, Category = Basic)
	int32 RawMeatCount; // 0

	UPROPERTY(VisibleAnywhere, Category = Basic)
	int32 GrilledMeatCount; // 1

	UPROPERTY(VisibleAnywhere, Category = Basic)
	int32 DearLeatherCount; // 2

	UPROPERTY(VisibleAnywhere, Category = Basic)
	int32 ZebraBoneCount; // 3

	UPROPERTY(VisibleAnywhere, Category = Basic)
	int32 BranchCount; // 4

	UPROPERTY(VisibleAnywhere, Category = Basic)
	int32 LionLeatherCount; // 5

	UPROPERTY(VisibleAnywhere, Category = Basic)
	int32 HornCount; // 6

	UPROPERTY(VisibleAnywhere, Category = Basic)
	int32 ArrowCount; // 7

	UPROPERTY(VisibleAnywhere, Category = Basic)
	int32 LeatherCount; // 8

	UPROPERTY(VisibleAnywhere, Category = Basic)
	int32 HardLeatherCount; // 9

	UPROPERTY(VisibleAnywhere, Category = Basic)
	int32 SunscreenCount; // 10

	UPROPERTY(VisibleAnywhere, Category = Basic)
	int32 CloakCount; // 11

	UPROPERTY(VisibleAnywhere, Category = Basic)
	int32 ArrowBagCount; // 12

	UPROPERTY(VisibleAnywhere, Category = Basic)
	int32 ArmorUpCount; // 13

	UPROPERTY(VisibleAnywhere, Category = Basic)
	int32 AttackUpCount; //14

	UPROPERTY(VisibleAnywhere, Category = Basic)
	int32 EssenceCount; // 15

	// 슬롯 이름과 인덱스
	UPROPERTY(VisibleAnywhere, Category = Basic)
	FString SaveSlotName;

	UPROPERTY(VisibleAnywhere, Category = Basic)
	int32 UserIndex;
};
