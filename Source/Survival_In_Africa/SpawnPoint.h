// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GameInfo.h"
#include "PatrolPoint.h"
#include "GameFramework/Actor.h"
#include "SpawnPoint.generated.h"

UCLASS()
class SURVIVAL_IN_AFRICA_API ASpawnPoint : public AActor
{
	GENERATED_BODY()
	
public:	
	ASpawnPoint();

protected:
	// 몬스터 타입에 대한 정보를 가지고 있는 변수
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Meta = (AllowPrivateAccess = "true"))
	TSubclassOf<class AAnimal> SpawnType;

	// 몬스터가 스폰하는데 걸리는 시간
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Meta = (AllowPrivateAccess = "true"))
	float SpawnTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Meta = (AllowPrivateAccess = "true"))
	TArray<APatrolPoint*> PatrolPointArray;

	float SpawnDuration; // 시간 계산을 위한 변수
	bool bSpawnEnable; // 스폰이 가능한지에 대한 변수
	class AAnimal* SpawnAnimal; // 몬스터 객체를 저장하는 변수

public:
	void Respawn();

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;

};
