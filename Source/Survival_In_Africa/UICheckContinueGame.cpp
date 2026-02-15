// Fill out your copyright notice in the Description page of Project Settings.

#include "UICheckContinueGame.h"
#include "Components/Button.h"

// 위젯 클래스의 생성자
void UUICheckContinueGame::NativeConstruct()
{
	Super::NativeConstruct();

	// 위젯 블루프린트의 버튼을 이름을 통해 가져온다
	YesButton = Cast<UButton>(GetWidgetFromName(TEXT("YesButton")));

	// 버튼 클릭시 호출될 델리게이트에 함수를 등록한다
	YesButton->OnClicked.AddDynamic(this, &UUICheckContinueGame::YesButtonCallback);
}

void UUICheckContinueGame::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

}

// Yes 버튼 클릭시 실행될 함수
void UUICheckContinueGame::YesButtonCallback()
{
	VisibleCheck(ESlateVisibility::Collapsed);
}

void UUICheckContinueGame::VisibleCheck(ESlateVisibility eVisibility)
{
	this->SetVisibility(eVisibility);
}
