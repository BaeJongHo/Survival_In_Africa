// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "AnimalAnim.h"
#include "ElephantAnim.generated.h"

UCLASS()
class SURVIVAL_IN_AFRICA_API UElephantAnim : public UAnimalAnim
{
	GENERATED_BODY()

public:
	UElephantAnim();

public:
	virtual void NativeInitializeAnimation();
	virtual void NativeUpdateAnimation(float DeltaSeconds);
	
};
