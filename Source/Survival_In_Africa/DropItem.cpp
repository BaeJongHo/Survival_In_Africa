// Fill out your copyright notice in the Description page of Project Settings.

#include "DropItem.h"
#include "MainGameMode.h"
#include "Inventory.h"
#include "InventoryItemData.h"
#include "Components/ListView.h"

ADropItem::ADropItem()
{
	PrimaryActorTick.bCanEverTick = true;

	CollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionBox"));
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	
	SetRootComponent(CollisionBox);
	Mesh->SetupAttachment(CollisionBox);

	CollisionBox->SetCollisionProfileName(TEXT("DropBox"));
	CollisionBox->SetBoxExtent(FVector(20.f, 20.f, 20.f));
	CollisionBox->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);

	static ConstructorHelpers::FObjectFinder<USoundWave> PickSoundAsset(TEXT("SoundWave'/Game/Audio_Asset/Environment/PickUp.PickUp'"));

	if (PickSoundAsset.Succeeded())
		PickSound = PickSoundAsset.Object;

	PickEnable = false;

	bOverlap = false;

	PickDuration = 0.f;
}

void ADropItem::BeginPlay()
{
	Super::BeginPlay();
	
	CollisionBox->OnComponentBeginOverlap.AddDynamic(this, &ADropItem::ItemBeginOverlap);

	AMainGameMode* GameMode = Cast<AMainGameMode>(GetWorld()->GetAuthGameMode());

	SurvivorStateWidget = GameMode->GetSurvivorStateWidget();
	Inventory = SurvivorStateWidget->GetInventory();
}

void ADropItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	PickDuration += DeltaTime;

	if (PickDuration >= 0.2f && !PickEnable)
		PickEnable = true;

	if (PickEnable && bOverlap)
	{
		// 줍는 소리 재생
		UGameplayStatics::PlaySoundAtLocation(this, PickSound, GetActorLocation(), 2.5f);

		// List에 아이템 세팅
		UListView* List = Inventory->GetList();
		UInventoryItemData* Data = Cast<UInventoryItemData>(List->GetItemAt(ItemIndex));
		Data->SetItemCount(Data->GetItemCount() + 1);

		// List 업데이트
		List->RegenerateAllEntries();

		// 액터 제거
		this->Destroy();
	}
}

// Overlap이 시작할 때 호출되는 함수
void ADropItem::ItemBeginOverlap(UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	bOverlap = true;
}

