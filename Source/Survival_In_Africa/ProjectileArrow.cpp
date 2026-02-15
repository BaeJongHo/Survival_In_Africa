// Fill out your copyright notice in the Description page of Project Settings.


#include "ProjectileArrow.h"
#include "PlayerSurvivor.h"

AProjectileArrow::AProjectileArrow()
{
	PrimaryActorTick.bCanEverTick = true;
	
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Particle = CreateDefaultSubobject<UParticleSystemComponent>(TEXT("Particle"));
	Movement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("Movement"));
	ArrowBox = CreateDefaultSubobject<UBoxComponent>(TEXT("ArrowBox"));
	
	SetRootComponent(Mesh);

	// 몬스터 객체와 충돌하는 프로파일 적용
	ArrowBox->SetCollisionProfileName(TEXT("PlayerAttack"));
	ArrowBox->SetBoxExtent(FVector(20.f, 20.f, 20.f));

	ArrowBox->SetupAttachment(Mesh);
	Particle->SetupAttachment(Mesh);

	Mesh->SetRelativeRotation(FRotator(-90.f, 0.f, 0.f));

	ArrowBox->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);

	static ConstructorHelpers::FObjectFinder<USoundWave> ArrowHitSoundAsset(TEXT("SoundWave'/Game/Variety_Audio_Asset/ArrowHitSound.ArrowHitSound'"));

	if (ArrowHitSoundAsset.Succeeded())
		ArrowHitSound = ArrowHitSoundAsset.Object;
}

void AProjectileArrow::BeginPlay()
{
	Super::BeginPlay();

	// 델리게이트에 생성한 함수 등록
	ArrowBox->OnComponentBeginOverlap.AddDynamic(this, &AProjectileArrow::ArrowBeginOverlap);
	ArrowBox->OnComponentEndOverlap.AddDynamic(this, &AProjectileArrow::ArrowEndOverlap);
}

void AProjectileArrow::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Overlap이 시작할 때 호출되는 함수
void AProjectileArrow::ArrowBeginOverlap(UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	APlayerSurvivor* Survivor = Cast<APlayerSurvivor>(GetWorld()->GetFirstPlayerController()->GetPawn());

	FDamageEvent DamageEvent;
	
	UGameplayStatics::PlaySoundAtLocation(this, ArrowHitSound, OtherActor->GetActorLocation(), 1.f, 1.f, 6.2f);

	// 여기서 OtherActor는 ProjectileArrow와 충돌한 객체, 즉 몬스터 객체이다
	float fDamage = OtherActor->TakeDamage(Survivor->GetSurvivorAttack() + 20.f, DamageEvent, GetWorld()->GetFirstPlayerController(), this);

	this->Destroy();
}

// Overlap이 끝날 때 호출되는 함수
void AProjectileArrow::ArrowEndOverlap(UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{

}