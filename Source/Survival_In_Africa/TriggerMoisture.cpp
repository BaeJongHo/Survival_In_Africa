// Fill out your copyright notice in the Description page of Project Settings.

#include "TriggerMoisture.h"
#include "PlayerSurvivor.h"

ATriggerMoisture::ATriggerMoisture()
{
	PrimaryActorTick.bCanEverTick = true;

	TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
	SetRootComponent(TriggerBox);

	// 프로파일 지정
	TriggerBox->SetCollisionProfileName(TEXT("TriggerMoisture"));
	TriggerBox->SetBoxExtent(FVector(20.f, 20.f, 20.f));
	TriggerBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
}

void ATriggerMoisture::BeginPlay()
{
	Super::BeginPlay();
	
	// 델리게이트에 생성한 함수 등록
	TriggerBox->OnComponentBeginOverlap.AddDynamic(this, &ATriggerMoisture::TriggerMoistureBeginOverlap);
	TriggerBox->OnComponentEndOverlap.AddDynamic(this, &ATriggerMoisture::TriggerMoistureEndOverlap);
}

void ATriggerMoisture::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Overlap이 시작할 때 호출되는 함수
void ATriggerMoisture::TriggerMoistureBeginOverlap(UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	APlayerSurvivor* Survivor = Cast<APlayerSurvivor>(OtherActor);

	// Overlap이 시작되면 플레이어의 bMoistureUp 변수를
	// true로 세팅해줘서 수분 게이지가 증가하도록 한다
	if (IsValid(Survivor))
		Survivor->SetMoistureUp(true);
}

// Overlap이 끝날 때 호출되는 함수
void ATriggerMoisture::TriggerMoistureEndOverlap(UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	APlayerSurvivor* Survivor = Cast<APlayerSurvivor>(OtherActor);
	
	// Overlap이 끝나면 플레이어의 bMoistureUp 변수를
	// false로 세팅해줘서 수분 게이지가 감소하도록 한다
	if (IsValid(Survivor))
		Survivor->SetMoistureUp(false);
}

