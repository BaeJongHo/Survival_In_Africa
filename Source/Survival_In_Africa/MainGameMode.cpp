// Fill out your copyright notice in the Description page of Project Settings.

#include "MainGameMode.h"
#include "PlayerSurvivor.h"
#include "SurvivorController.h"
#include "Components/WidgetComponent.h"

AMainGameMode::AMainGameMode()
{
	static ConstructorHelpers::FClassFinder<APlayerSurvivor> PlayerClass(TEXT("Blueprint'/Game/Player/BPPlayerSurvivor.BPPlayerSurvivor_C'"));

	if (PlayerClass.Succeeded())
		DefaultPawnClass = PlayerClass.Class;

	static ConstructorHelpers::FClassFinder<ASurvivorController> ControllerClass(TEXT("Blueprint'/Game/Player/BPSurvivorController.BPSurvivorController_C'"));
	
	if (ControllerClass.Succeeded())
		PlayerControllerClass = ControllerClass.Class;

	// 블루프린트 클래스를 받아온다
	static ConstructorHelpers::FClassFinder<UUISurvivorState> SurvivorStateWidgetAsset(TEXT("WidgetBlueprint'/Game/UI/UI_SurvivorState.UI_SurvivorState_C'"));

	if (SurvivorStateWidgetAsset.Succeeded())
		SurvivorStateWidgetClass = SurvivorStateWidgetAsset.Class;

	static ConstructorHelpers::FObjectFinder<USoundCue> MainMusicAsset(TEXT("SoundCue'/Game/FantasyOrchestral/cues/MainGameSound.MainGameSound'"));

	if (MainMusicAsset.Succeeded())
		MainMusicCue = MainMusicAsset.Object;

	AudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("AudioComponent"));
	AudioComponent->bAutoActivate = false;
}

void AMainGameMode::BeginPlay()
{
	Super::BeginPlay();

	AudioComponent->SetSound(MainMusicCue);
	AudioComponent->Play();

	if (IsValid(SurvivorStateWidgetClass))
	{
		SurvivorStateWidget = Cast<UUISurvivorState>(CreateWidget(GetWorld(), SurvivorStateWidgetClass));

		if (IsValid(SurvivorStateWidget))
		{
			// 위젯을 뷰포트에 띄우는 함수
			SurvivorStateWidget->AddToViewport();
		}
	}
}
