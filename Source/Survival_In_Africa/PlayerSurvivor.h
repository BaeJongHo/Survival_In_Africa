// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GameInfo.h"
#include "ProjectileArrow.h"
#include "MainGameInstance.h"
#include "SaveSurvivorState.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/Character.h"
#include "PlayerSurvivor.generated.h"

USTRUCT(Atomic, BlueprintType)
struct FSurvivorState
{
	GENERATED_USTRUCT_BODY()

public:
	FSurvivorState()
	{
	}
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Meta = (AllowPrivateAccess = "true"))
	float	fAttack;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Meta = (AllowPrivateAccess = "true"))
	float	fArmor;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Meta = (AllowPrivateAccess = "true"))
	int32	iHP;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Meta = (AllowPrivateAccess = "true"))
	int32	iHPMax;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Meta = (AllowPrivateAccess = "true"))
	int32	iMoisture;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Meta = (AllowPrivateAccess = "true"))
	int32	iMoistureMax;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Meta = (AllowPrivateAccess = "true"))
	int32	iArrowNum;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Meta = (AllowPrivateAccess = "true"))
	int32	iArrowNumMax;
};

UCLASS()
class SURVIVAL_IN_AFRICA_API APlayerSurvivor : public ACharacter
{
	GENERATED_BODY()

public:
	APlayerSurvivor();

protected:
	UPROPERTY(Category = Camera, VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	UCameraComponent* Camera;

	UPROPERTY(Category = Camera, VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	USpringArmComponent* Arm;

	UPROPERTY(Category = Collision, VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	UBoxComponent* WeaponBox;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Meta = (AllowPrivateAccess = "true"))
	FSurvivorState SurvivorState;

	UPROPERTY(Category = ArrowAttack, VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	TSubclassOf<AProjectileArrow> ProjectileArrowClass;

	class UUISurvivorState* SurvivorStateWidget;

	class UUIGameEnding* GameEndingWidget;

	class UUISurvivorBar* SurvivorBar;

	class UInventory* Inventory;
	class UListView* List;

	class URecipe* Recipe;
	
	class UUISetting* Setting;

	class UUIArrowState* ArrowState;

	class UUIAttackState* AttackState;

	class UUIDiedMessage* DiedMessage;

	class UUISurvivorStatWindow* SurvivorStatWindow;

	class ASurvivorController* SurvivorController;

	float MoistureDuration;
	float MoistureMax;
	float MoistureUpDuration;
	float MoistureUpMax;
	bool MoistureDeathEnable;

	bool SunscreenAble;
	bool CloakAble;

	class USurvivorAnim* SurvivorAnim;
	bool bBeginOverlapEnable;

	bool bMoistureUp;

	bool bAttack;

	bool bMotionEnable;

protected:
	class USoundWave* MakingSound;
	class USoundWave* UnMakingSound;
	class USoundWave* SwordSlashSound;
	class USoundWave* RawMeatEatingSound;
	class USoundWave* GrilledMeatEatingSound;
	class USoundWave* ArmorUpSound;
	class USoundWave* AttackUpSound;
	class USoundWave* WaterDrainSound;
	class USoundWave* HitSound;
	class USoundWave* DeathSound;
	class USoundWave* WeaponChangeSound;
	class USoundWave* OpenSound;

protected:
	virtual void BeginPlay() override;

public:	
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

private:
	void MoveFront(float fScale);
	void MoveSide(float fScale);
	void RotationZ(float fScale);
	void JumpKey();
	void Attack();
	void NormalSwitch();
	void SwordSwitch();
	void BowSwitch();
	void OpenInventory();
	void OpenRecipe();
	void OpenSetting();
	void OpenStat();

public:
	void EnableWeaponCollision(bool bEnable);
	void SetBeginOverlapEnable(bool bBeginOverlap);
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser);
	void ArrowAttack();
	void SaveSurvivorState();

public:
	int32 GetArrowNum();
	void ReduceArrowNum();

	float GetSurvivorAttack()
	{
		return SurvivorState.fAttack;
	}

	bool GetMotionEnable()
	{
		return bMotionEnable;
	}

	int32 GetHP()
	{
		return SurvivorState.iHP;
	}

	bool GetEndingEnable();

public:
	void SetPlayerStateUpdate(int32 Index);
	void MakeItem(int32 Index);
	void SetMoistureUp(bool MoistureUp);

	void SetbAttack(bool Attack)
	{
		bAttack = Attack;
	}

	void SetMotionEnable(bool MotionEnable)
	{
		bMotionEnable = MotionEnable;
	}

public:
	// 충돌이 시작할시에 호출되는 델리게이트에 등록하는 함수
	UFUNCTION()
	void WeaponBeginOverlap(UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);
	
	// 충돌이 종료될시에 호출되는 델리게이트에 등록하는 함수
	UFUNCTION()
	void WeaponEndOverlap(UPrimitiveComponent* OverlappedComponent,
		AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
};

