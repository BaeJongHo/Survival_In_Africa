// Fill out your copyright notice in the Description page of Project Settings.

#include "EndingGameMode.h"
#include "StartPlayerController.h"
#include "UIGameEnding.h"

AEndingGameMode::AEndingGameMode()
{
	static ConstructorHelpers::FClassFinder<UUIGameEnding> GameEndingWidgetAsset(TEXT("WidgetBlueprint'/Game/UI/UI_GameEnding.UI_GameEnding_C'"));

	if (GameEndingWidgetAsset.Succeeded())
		GameEndingWidgetClass = GameEndingWidgetAsset.Class;

	static ConstructorHelpers::FClassFinder<AStartPlayerController>	ControllerClass(TEXT("Blueprint'/Game/Player/BPStartPlayerController.BPStartPlayerController_C'"));

	if (ControllerClass.Succeeded())
		PlayerControllerClass = ControllerClass.Class;

	static ConstructorHelpers::FObjectFinder<USoundWave> EndingSoundAsset(TEXT("SoundWave'/Game/Variety_Audio_Asset/EndingSound.EndingSound'"));

	if (EndingSoundAsset.Succeeded())
		EndingSound = EndingSoundAsset.Object;
}

// 프로그램이 시작하면 호출되는 함수
void AEndingGameMode::BeginPlay()
{
	Super::BeginPlay();

	if (IsValid(GameEndingWidgetClass))
	{
		// 위젯을 생성한다
		GameEndingWidget = Cast<UUIGameEnding>(CreateWidget(GetWorld(), GameEndingWidgetClass));

		if (IsValid(GameEndingWidget))
		{
			UGameplayStatics::PlaySound2D(this, EndingSound);

			// 위젯을 뷰포트에 추가한다
			GameEndingWidget->AddToViewport();
		}
	}
}
