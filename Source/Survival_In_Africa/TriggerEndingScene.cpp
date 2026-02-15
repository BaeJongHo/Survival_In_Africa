// Fill out your copyright notice in the Description page of Project Settings.


#include "TriggerEndingScene.h"
#include "PlayerSurvivor.h"
#include "SurvivorAnim.h"
#include "MainGameMode.h"


ATriggerEndingScene::ATriggerEndingScene()
{
	PrimaryActorTick.bCanEverTick = true;

	TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
	SetRootComponent(TriggerBox);

	// 프로파일 지정
	TriggerBox->SetCollisionProfileName(TEXT("TriggerEnding"));
	TriggerBox->SetBoxExtent(FVector(20.f, 20.f, 20.f));
	TriggerBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);

	bTriggerEnable = true;
}

void ATriggerEndingScene::BeginPlay()
{
	Super::BeginPlay();

	// 델리게이트에 생성한 함수 등록
	TriggerBox->OnComponentBeginOverlap.AddDynamic(this, &ATriggerEndingScene::TriggerEndingSceneBeginOverlap);
	TriggerBox->OnComponentEndOverlap.AddDynamic(this, &ATriggerEndingScene::TriggerEndingSceneEndOverlap);
}

void ATriggerEndingScene::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Overlap이 시작할 때 호출되는 함수
void ATriggerEndingScene::TriggerEndingSceneBeginOverlap(UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	if (bTriggerEnable)
	{
		// 한번만 실행되도록 설정
		bTriggerEnable = false;

		APlayerSurvivor* Survivor = Cast<APlayerSurvivor>(GetWorld()->GetFirstPlayerController()->GetPawn());

		if (IsValid(Survivor))
		{
			// 플레이어가 Game Ending할 상태인지를 확인하는 함수
			if (Survivor->GetEndingEnable())
			{
				USurvivorAnim* SurvivorAnim = Cast<USurvivorAnim>(Survivor->GetMesh()->GetAnimInstance());

				if (IsValid(SurvivorAnim))
					SurvivorAnim->SetAnimType(ESurvivorAnim::Idle);

				// Ending 레벨로 넘겨준다
				UGameplayStatics::OpenLevel(GetWorld(), TEXT("Ending"));
			}
		}
	}
}

// Overlap이 끝날 때 호출되는 함수
void ATriggerEndingScene::TriggerEndingSceneEndOverlap(UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	bTriggerEnable = true;
}

