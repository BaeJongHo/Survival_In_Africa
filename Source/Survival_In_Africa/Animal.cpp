// Fill out your copyright notice in the Description page of Project Settings.


#include "Animal.h"

AAnimal::AAnimal()
{
	PrimaryActorTick.bCanEverTick = true;

	SpawnPoint = nullptr;

	iMovePoint = 0;
	iMovePointDir = 1;

	static ConstructorHelpers::FClassFinder<ADropItem> ItemAsset(TEXT("Blueprint'/Game/Item/BPDropItem.BPDropItem_C'"));

	if (ItemAsset.Succeeded())
		DropItemClass = ItemAsset.Class;
}

void AAnimal::AddPatrolPoint(APatrolPoint* point)
{
	PatrolPointArray.Add(point);
}

void AAnimal::BeginPlay()
{
	Super::BeginPlay();

	AnimalAnim = Cast<UAnimalAnim>(GetMesh()->GetAnimInstance());

	UMainGameInstance* GameInst = GetGameInstance<UMainGameInstance>();

	const FAnimalInfo* pAnimalInfo = GameInst->FindAnimalInfo(AnimalName);

	if (pAnimalInfo)
	{
		AnimalState.fAttack = pAnimalInfo->Attack;
		AnimalState.fArmor = pAnimalInfo->Armor;
		AnimalState.iHP = pAnimalInfo->HP;
		AnimalState.iHPMax = pAnimalInfo->HPMax;
		AnimalState.iMP = pAnimalInfo->MP;
		AnimalState.iMPMax = pAnimalInfo->MPMax;
		fTraceRange = pAnimalInfo->TraceRange;
		fAttackRange = pAnimalInfo->AttackRange;
	}

	const FAnimalItemInfo* pAnimalItemInfo = GameInst->FindAnimalItemInfo(AnimalName);

	if (pAnimalItemInfo)
	{
		AnimalItem.sItemName = pAnimalItemInfo->ItemName;
		AnimalItem.iItemIndex = pAnimalItemInfo->ItemIndex;
	}
}

void AAnimal::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Actor 클래스에 존재하는 언리얼이 제공해주는 데미지 함수
float AAnimal::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent,
	class AController* EventInstigator, AActor* DamageCauser)
{
	float fDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	
	return fDamage;
}

void AAnimal::SetAnimType(EAnimalAnim eAnimType)
{
	if (IsValid(AnimalAnim))
		AnimalAnim->SetAnimType(eAnimType);
}

void AAnimal::AttackEnd()
{
	bAttack = false;

	// 저장된 델리게이트들을 모두 불러온다
	OnAttackEnd.Broadcast();

	// 저장된 델리게이트들을 모두 제거한다
	for (FDelegateHandle& handle : AttackEndHandle)
	{
		OnAttackEnd.Remove(handle);
	}
}

void AAnimal::Death()
{
	// 아이템이 생성될 위치 = 몬스터의 위치
	FVector vPos = this->GetActorLocation();

	// 스폰 파라미터를 설정한다
	FActorSpawnParameters params;
	params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	// 월드에 액터를 배치한다
	ADropItem* Item = GetWorld()->SpawnActor<ADropItem>(DropItemClass, vPos, GetActorRotation(), params);

	// 몬스터마다 드랍하는 아이템이 다르기 때문에 Index 세팅
	if (IsValid(Item))
		Item->SetItemIndex(AnimalItem.iItemIndex);

	if (SpawnPoint)
		SpawnPoint->Respawn();

	Destroy();
}
