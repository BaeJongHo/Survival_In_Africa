// Fill out your copyright notice in the Description page of Project Settings.


#include "SpawnPoint.h"
#include "Animal.h"

ASpawnPoint::ASpawnPoint()
{
	PrimaryActorTick.bCanEverTick = true;

	bSpawnEnable = true;
	SpawnTime = 1.f;
	SpawnDuration = 0.f;

	SpawnAnimal = nullptr;
}

// 몬스터가 죽었을시에 다시 스폰해주는 함수
void ASpawnPoint::Respawn()
{
	if (!IsValid(SpawnType))
		return;

	bSpawnEnable = true; // 스폰이 가능하도록 설정
	SpawnTime = 20.f;
	SpawnDuration = 0.f;

	SpawnAnimal = nullptr;
}

void ASpawnPoint::BeginPlay()
{
	Super::BeginPlay();
	
}

void ASpawnPoint::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (IsValid(SpawnType))
	{
		if (bSpawnEnable)
		{
			SpawnDuration += DeltaTime;

			// SpawnDuration과 SpawnTime을 비교해서 몬스터를 생성할지 판단한다
			if (SpawnDuration >= SpawnTime)
			{
				SpawnDuration = 0.f; // 생성시에 0으로 초기화
				bSpawnEnable = false; // 몬스터가 한마리만 생성되야 하므로 false로 초기화

				// 몬스터 월드에 배치
				FActorSpawnParameters params;
				params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
				SpawnAnimal = GetWorld()->SpawnActor<AAnimal>(SpawnType, GetActorLocation(), GetActorRotation(), params);

				// 몬스터가 죽을시에 리스폰을 위해서 현재 스폰 포인트에 대한 정보를 몬스터 객체에게 전달한다
				SpawnAnimal->SetSpawnPoint(this);

				for (APatrolPoint* point : PatrolPointArray)
				{
					SpawnAnimal->AddPatrolPoint(point);
				}
			}
		}
	}
}

