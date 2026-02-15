// Fill out your copyright notice in the Description page of Project Settings.


#include "SurvivorAnim.h"
#include "PlayerSurvivor.h"
#include "SurvivorController.h"

USurvivorAnim::USurvivorAnim()
{
	Dir = (uint8)EDir::Front;
	State = (uint8)EState::Normal;
	AnimType = (uint8)ESurvivorAnim::Idle;

	static ConstructorHelpers::FObjectFinder<UAnimMontage> Attack1Asset(TEXT("AnimMontage'/Game/Player/MTGSwordAttack.MTGSwordAttack'"));

	if (Attack1Asset.Succeeded())
		Attack1Montage = Attack1Asset.Object;

	static ConstructorHelpers::FObjectFinder<UAnimMontage> Attack2Asset(TEXT("AnimMontage'/Game/Player/MTGBowAttack.MTGBowAttack'"));

	if (Attack2Asset.Succeeded())
		Attack2Montage = Attack2Asset.Object;

	static ConstructorHelpers::FObjectFinder<UAnimMontage> NormalDeathAsset(TEXT("AnimMontage'/Game/Player/MTGNormalDeath.MTGNormalDeath'"));

	if (NormalDeathAsset.Succeeded())
		NormalDeathMontage = NormalDeathAsset.Object;

	static ConstructorHelpers::FObjectFinder<UAnimMontage> SwordDeathAsset(TEXT("AnimMontage'/Game/Player/MTGSwordDeath.MTGSwordDeath'"));

	if (SwordDeathAsset.Succeeded())
		SwordDeathMontage = SwordDeathAsset.Object;

	static ConstructorHelpers::FObjectFinder<UAnimMontage> BowDeathAsset(TEXT("AnimMontage'/Game/Player/MTGBowDeath.MTGBowDeath'"));

	if (BowDeathAsset.Succeeded())
		BowDeathMontage = BowDeathAsset.Object;

	static ConstructorHelpers::FObjectFinder<USoundWave> ArrowProjectileAsset(TEXT("SoundWave'/Game/Variety_Audio_Asset/ArrowShotSound.ArrowShotSound'"));

	if (ArrowProjectileAsset.Succeeded())
		ArrowProjectileSound = ArrowProjectileAsset.Object;

	static ConstructorHelpers::FObjectFinder<USoundWave> ArrowZeroSoundAsset(TEXT("SoundWave'/Game/Variety_Audio_Asset/ArrowZeroSound.ArrowZeroSound'"));

	if (ArrowZeroSoundAsset.Succeeded())
		ArrowZeroSound = ArrowZeroSoundAsset.Object;

	static ConstructorHelpers::FObjectFinder<USoundWave> SwordSwingSoundAsset(TEXT("SoundWave'/Game/Variety_Audio_Asset/SwordSwingSound.SwordSwingSound'"));

	if (SwordSwingSoundAsset.Succeeded())
		SwordSwingSound = SwordSwingSoundAsset.Object;
}

void USurvivorAnim::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();
}

void USurvivorAnim::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	APlayerSurvivor* pOwner = Cast<APlayerSurvivor>(TryGetPawnOwner());

	if (IsValid(pOwner))
	{
		// 죽었을시에 실행안함
		if (pOwner->GetMotionEnable())
		{
			UCharacterMovementComponent* pMovement = pOwner->GetCharacterMovement();

			if (IsValid(pMovement))
			{
				if (pMovement->IsMovingOnGround())
				{
					if (pMovement->Velocity.Size() > 0.f)
					{
						AnimType = (uint8)ESurvivorAnim::Run;
					}
					else
					{
						AnimType = (uint8)ESurvivorAnim::Idle;
					}
				}
			}
		}
	}
}

void USurvivorAnim::SetAnimType(ESurvivorAnim eAnimType)
{
	AnimType = (uint8)eAnimType;
}

void USurvivorAnim::AnimNotify_AttackStart()
{
	APlayerSurvivor* pOwner = Cast<APlayerSurvivor>(TryGetPawnOwner());

	if (IsValid(pOwner))
	{
		UGameplayStatics::PlaySoundAtLocation(this, SwordSwingSound, pOwner->GetActorLocation(), 3.f);
		pOwner->EnableWeaponCollision(true);
		pOwner->SetbAttack(true);
	}
}

void USurvivorAnim::AnimNotify_AttackEnd()
{
	AnimType = (uint8)ESurvivorAnim::Idle;

	APlayerSurvivor* pOwner = Cast<APlayerSurvivor>(TryGetPawnOwner());

	if (IsValid(pOwner))
	{
		pOwner->EnableWeaponCollision(false);
		pOwner->SetBeginOverlapEnable(true);
		pOwner->SetbAttack(false);
	}
}

void USurvivorAnim::AnimNotify_ArrowStart()
{
	APlayerSurvivor* pOwner = Cast<APlayerSurvivor>(TryGetPawnOwner());

	if (IsValid(pOwner))
	{
		pOwner->SetbAttack(true);
	}

}

void USurvivorAnim::AnimNotify_ArrowProjectile()
{
	APlayerSurvivor* pOwner = Cast<APlayerSurvivor>(TryGetPawnOwner());

	if (IsValid(pOwner))
	{
		pOwner->ArrowAttack();
	}

	pOwner->SetbAttack(false);
}

void USurvivorAnim::AnimNotify_DeathEnd()
{
	// 레벨을 바꿔주는 함수
	UGameplayStatics::OpenLevel(GetWorld(), TEXT("Start"));
}

void USurvivorAnim::Jump()
{
	AnimType = (uint8)ESurvivorAnim::Jump;
}

void USurvivorAnim::Attack()
{
	APlayerSurvivor* pOwner = Cast<APlayerSurvivor>(TryGetPawnOwner());

	if (IsValid(pOwner))
	{
		// 칼 공격
		if (!Montage_IsPlaying(Attack1Montage) && State == (uint8)EState::Sword)
		{
			Montage_Play(Attack1Montage);
		}
		// 화살 공격
		else if (!Montage_IsPlaying(Attack2Montage) && State == (uint8)EState::Bow)
		{
			// 화살이 있는 경우 애니메이션 재생
			if (pOwner->GetArrowNum() > 0)
			{
				// 특정 지점에서 사운드 재생하는 함수
				UGameplayStatics::PlaySoundAtLocation(this, ArrowProjectileSound, pOwner->GetActorLocation(), 1.f, 1.f, 0.9f);

				Montage_Play(Attack2Montage);
			}

			// 화살이 없는 경우 사운드 재생
			else
			{
				UGameplayStatics::PlaySoundAtLocation(this, ArrowZeroSound, pOwner->GetActorLocation());
			}
		}
	}
}

void USurvivorAnim::SurvivorDeath()
{
	// Normal 상태
	if (!Montage_IsPlaying(NormalDeathMontage) && State == (uint8)EState::Normal)
	{
		Montage_Play(NormalDeathMontage);
	}
	// Sword 상태
	else if (!Montage_IsPlaying(SwordDeathMontage) && State == (uint8)EState::Sword)
	{
		Montage_Play(SwordDeathMontage);
	}
	// Bow 상태
	else if (!Montage_IsPlaying(BowDeathMontage) && State == (uint8)EState::Bow)
	{
		Montage_Play(BowDeathMontage);
	}
}
