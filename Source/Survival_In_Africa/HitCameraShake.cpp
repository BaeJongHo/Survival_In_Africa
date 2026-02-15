// Fill out your copyright notice in the Description page of Project Settings.


#include "HitCameraShake.h"

UHitCameraShake::UHitCameraShake()
{
	// 0.5초 동안 실행
	OscillationDuration = 0.5f;
	
	//Amplitude : 세기, Frequency : 주파수
	LocOscillation.Y.Amplitude = 1.f;
	LocOscillation.Y.Frequency = 100.f;
	LocOscillation.Z.Amplitude = 1.f;
	LocOscillation.Z.Frequency = 100.f;

	/*FOVOscillation.Amplitude = 1.f;
	FOVOscillation.Frequency = 100.f;*/
	
	// true로 해줘야 한번씩만 떨림
	bSingleInstance = true;
}
