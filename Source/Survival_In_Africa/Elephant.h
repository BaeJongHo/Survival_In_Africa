// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "PredatorAnimal.h"
#include "Elephant.generated.h"

UCLASS()
class SURVIVAL_IN_AFRICA_API AElephant : public APredatorAnimal
{
	GENERATED_BODY()

public:
	AElephant();

protected:
	class UElephantAnim* ElephantAnim;

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser);
	
};
