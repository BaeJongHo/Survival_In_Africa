// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "SpawnPoint.h"
#include "DropItem.h"
#include "AnimalAnim.h"
#include "MainGameInstance.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "GameFramework/Character.h"
#include "Animal.generated.h"

// 공격이 종료되었을 때 호출될 함수를 등록할 델리게이트를 만든다
DECLARE_MULTICAST_DELEGATE(FOnAttackEndDelegate)

USTRUCT(Atomic, BlueprintType)
struct FAnimalState
{
	GENERATED_USTRUCT_BODY()

public:
	FAnimalState()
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
	int32	iMP;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Meta = (AllowPrivateAccess = "true"))
	int32	iMPMax;
};

USTRUCT(Atomic, BlueprintType)
struct FAnimalItem
{
	GENERATED_USTRUCT_BODY()

public:
	FAnimalItem()
	{
	}

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Meta = (AllowPrivateAccess = "true"))
	FString sItemName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Meta = (AllowPrivateAccess = "true"))
	int32 iItemIndex;
};

UCLASS()
class SURVIVAL_IN_AFRICA_API AAnimal : public ACharacter
{
	GENERATED_BODY()

public:
	AAnimal();

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Meta = (AllowPrivateAccess = "true"))
	ASpawnPoint* SpawnPoint;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Meta = (AllowPrivateAccess = "true"))
	float fTraceRange;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Meta = (AllowPrivateAccess = "true"))
	float fAttackRange;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Meta = (AllowPrivateAccess = "true"))
	TArray<APatrolPoint*> PatrolPointArray;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Meta = (AllowPrivateAccess = "true"))
	FAnimalState AnimalState;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Meta = (AllowPrivateAccess = "true"))
	FAnimalItem AnimalItem;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Meta = (AllowPrivateAccess = "true"))
	FName AnimalName;

	UPROPERTY(Category = Item, VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	TSubclassOf<ADropItem> DropItemClass;

	int32 iMovePoint;
	int32 iMovePointDir;

	bool bAttack;

	FOnAttackEndDelegate OnAttackEnd;
	TArray<FDelegateHandle> AttackEndHandle;

	class UAnimalAnim* AnimalAnim;

	bool bDeathEnable;

public:
	void AddPatrolPoint(APatrolPoint* point);

	int32 GetPatrolPointCount() const
	{
		return PatrolPointArray.Num();
	}

	APatrolPoint* GetPatrolPoint()
	{
		return PatrolPointArray[iMovePoint];
	}

	void NextPatrolPoint()
	{
		iMovePoint += iMovePointDir;

		if (iMovePoint == PatrolPointArray.Num())
		{
			iMovePointDir = -1;
			iMovePoint = PatrolPointArray.Num() - 2;
		}
		else if (iMovePoint == -1)
		{
			iMovePointDir = 1;
			iMovePoint = 0;
		}
	}

public:
	float GetAttackDamage()	const
	{
		return AnimalState.fAttack;
	}

public:
	template <typename T>
	void AddAttackEndDelegate(T* pObj, void(T::* pFunc)())
	{
		// 핸들을 생성한다
		FDelegateHandle handle = OnAttackEnd.AddUObject(pObj, pFunc);

		AttackEndHandle.Add(handle); // 핸들 추가
	}

public:
	float GetTraceRange() const
	{
		return fTraceRange;
	}

	float GetAttackRange() const
	{
		return fAttackRange;
	}

	void Attack()
	{
		bAttack = true;
	}

	bool GetAttack() const
	{
		return bAttack;
	}

public:
	void SetSpawnPoint(ASpawnPoint* Point)
	{
		SpawnPoint = Point;
	}
	void SetDeathEnable(bool DeathEnable)
	{
		bDeathEnable = DeathEnable;
	}

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser);

public:
	void SetAnimType(EAnimalAnim eAnimType);

public:
	void AttackEnd();
	void Death();
};
