// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GameInfo.h"
#include "GameFramework/Actor.h"
#include "DropItem.generated.h"

UCLASS()
class SURVIVAL_IN_AFRICA_API ADropItem : public AActor
{
	GENERATED_BODY()
	
public:	
	ADropItem();

protected:
	UPROPERTY(Category = Mesh, VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* Mesh;

	UPROPERTY(Category = Collision, VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	UBoxComponent* CollisionBox;

	int32 ItemIndex;

	class UUISurvivorState* SurvivorStateWidget;

	class UInventory* Inventory;

	bool PickEnable;

	bool bOverlap;

	float PickDuration;

protected:
	class USoundWave* PickSound;

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;

public:
	int32 GetItemIndex()
	{
		return ItemIndex;
	}

public:
	void SetItemIndex(int32 Index)
	{
		ItemIndex = Index;
	}

public:
	// 충돌이 시작할시에 호출되는 델리게이트에 등록하는 함수
	UFUNCTION()
	void ItemBeginOverlap(UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);
};
