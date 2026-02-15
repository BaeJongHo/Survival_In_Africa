// Fill out your copyright notice in the Description page of Project Settings.

#include "UICheckNewGame.h"
#include "Components/Button.h"
#include "MainGameInstance.h"
#include "SaveSurvivorState.h"

// 위젯 클래스의 생성자
void UUICheckNewGame::NativeConstruct()
{
	Super::NativeConstruct();

	// 위젯 블루프린트의 버튼을 이름을 통해 가져온다
	YesButton = Cast<UButton>(GetWidgetFromName(TEXT("YesButton")));
	NoButton = Cast<UButton>(GetWidgetFromName(TEXT("NoButton")));

	// 버튼 클릭시 호출될 델리게이트에 함수를 등록한다
	YesButton->OnClicked.AddDynamic(this, &UUICheckNewGame::YesButtonCallback);
	NoButton->OnClicked.AddDynamic(this, &UUICheckNewGame::NoButtonCallback);
}

void UUICheckNewGame::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

}

// Yes 버튼 클릭시 실행될 함수
void UUICheckNewGame::YesButtonCallback()
{
	UMainGameInstance* GameInst = GetGameInstance<UMainGameInstance>();
	GameInst->SetContinueGame(false);

	// 레벨을 바꿔주는 함수
	UGameplayStatics::OpenLevel(GetWorld(), TEXT("Africa"));
}

// No 버튼 클릭시 실행될 함수
void UUICheckNewGame::NoButtonCallback()
{
	VisibleCheck(ESlateVisibility::Collapsed);
}

void UUICheckNewGame::VisibleCheck(ESlateVisibility eVisibility)
{
	this->SetVisibility(eVisibility);
}
