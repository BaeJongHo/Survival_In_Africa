// Fill out your copyright notice in the Description page of Project Settings.


#include "PredatorAnimal.h"
#include "PredatorAIController.h"

APredatorAnimal::APredatorAnimal()
{
	PrimaryActorTick.bCanEverTick = true;
	
	static ConstructorHelpers::FObjectFinder<USoundWave> WolfDeathSoundAsset(TEXT("SoundWave'/Game/Variety_Audio_Asset/AnimalDeathSound/WolfDeathSound.WolfDeathSound'"));

	if (WolfDeathSoundAsset.Succeeded())
		WolfDeathSound = WolfDeathSoundAsset.Object;

	static ConstructorHelpers::FObjectFinder<USoundWave> LionDeathSoundAsset(TEXT("SoundWave'/Game/Variety_Audio_Asset/AnimalDeathSound/LionDeathSound.LionDeathSound'"));

	if (LionDeathSoundAsset.Succeeded())
		LionDeathSound = LionDeathSoundAsset.Object;

	static ConstructorHelpers::FObjectFinder<USoundWave> RhinoDeathSoundAsset(TEXT("SoundWave'/Game/Variety_Audio_Asset/AnimalDeathSound/RhinoDeathSound.RhinoDeathSound'"));

	if (RhinoDeathSoundAsset.Succeeded())
		RhinoDeathSound = RhinoDeathSoundAsset.Object;

	static ConstructorHelpers::FObjectFinder<USoundWave> ElephantDeathSoundAsset(TEXT("SoundWave'/Game/Variety_Audio_Asset/AnimalDeathSound/ElephantDeathSound.ElephantDeathSound'"));

	if (ElephantDeathSoundAsset.Succeeded())
		ElephantDeathSound = ElephantDeathSoundAsset.Object;

	bDeathEnable = true;
}

void APredatorAnimal::BeginPlay()
{
	Super::BeginPlay();

}

void APredatorAnimal::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (AnimalState.iHP <= 0)
	{
		if (bDeathEnable)
		{
			bDeathEnable = false;
			if (IsValid(AnimalAnim))
			{
				AnimalAnim->SetAnimType(EAnimalAnim::Death);
			}
		}
	}
}

// Actor 클래스에 존재하는 언리얼이 제공해주는 데미지 함수
float APredatorAnimal::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent,
	class AController* EventInstigator, AActor* DamageCauser)
{
	float fDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	// 현재 체력에서 fDamage의 크기만큼 감소시킨다
	AnimalState.iHP -= (int32)(DamageAmount - AnimalState.fArmor);

	// 만약 HP가 0보다 작아진다면 Death 모션 적용
	if (AnimalState.iHP <= 0)
	{
		AnimalState.iHP = 0;

		if (IsValid(AnimalAnim))
		{
			AnimalAnim->SetAnimType(EAnimalAnim::Death);

			if (AnimalName == TEXT("Wolf"))
				UGameplayStatics::PlaySoundAtLocation(this, WolfDeathSound, GetActorLocation());
			else if (AnimalName == TEXT("Lion"))
				UGameplayStatics::PlaySoundAtLocation(this, LionDeathSound, GetActorLocation());
			else if (AnimalName == TEXT("Rhino"))
				UGameplayStatics::PlaySoundAtLocation(this, RhinoDeathSound, GetActorLocation(), 0.5f);
			else if (AnimalName == TEXT("Elephant"))
				UGameplayStatics::PlaySoundAtLocation(this, ElephantDeathSound, GetActorLocation(), 3.5f);
		}

		GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		CollisionBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);

		APredatorAIController* pPredatorController = GetController<APredatorAIController>();

		if (IsValid(pPredatorController))
		{
			UBehaviorTreeComponent* BT = Cast<UBehaviorTreeComponent>(pPredatorController->GetBrainComponent());

			if (IsValid(BT))
				BT->StopTree();
		}
	}
	return fDamage;
}
