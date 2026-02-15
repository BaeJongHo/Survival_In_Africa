// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Animal.h"
#include "PreyAnimal.generated.h"

UCLASS()
class SURVIVAL_IN_AFRICA_API APreyAnimal : public AAnimal
{
	GENERATED_BODY()

public:
	APreyAnimal();

protected:
	UPROPERTY(Category = Collision, VisibleAnywhere, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	UBoxComponent* CollisionBox;

protected:
	class USoundWave* PigDeathSound;
	class USoundWave* DeerDeathSound;
	class USoundWave* ZebraDeathSound;

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser);

};
