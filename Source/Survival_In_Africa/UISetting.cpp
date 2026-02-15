// Fill out your copyright notice in the Description page of Project Settings.


#include "UISetting.h"
#include "Components/Button.h"
#include "PlayerSurvivor.h"

// 위젯 클래스의 생성자
void UUISetting::NativeConstruct()
{
	Super::NativeConstruct();

	// 위젯 블루프린트의 버튼을 이름을 통해 가져온다
	PlayButton = Cast<UButton>(GetWidgetFromName(TEXT("PlayButton")));
	SaveButton = Cast<UButton>(GetWidgetFromName(TEXT("SaveButton")));
	ExitButton = Cast<UButton>(GetWidgetFromName(TEXT("ExitButton")));

	// 버튼 클릭시 호출될 델리게이트에 함수를 등록한다
	PlayButton->OnClicked.AddDynamic(this, &UUISetting::PlayButtonCallback);
	SaveButton->OnClicked.AddDynamic(this, &UUISetting::SaveButtonCallback);
	ExitButton->OnClicked.AddDynamic(this, &UUISetting::ExitButtonCallback);
}

void UUISetting::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

}

// Play 버튼 클릭시 실행될 함수
void UUISetting::PlayButtonCallback()
{
	// 메뉴 창을 안보이게 설정한다
	VisibleSetting(ESlateVisibility::Collapsed);
}

// Save 버튼 클릭시 실행될 함수
void UUISetting::SaveButtonCallback()
{
	APlayerSurvivor* pOwner = Cast<APlayerSurvivor>(GetWorld()->GetFirstPlayerController()->GetPawn());

	if (IsValid(pOwner))
		pOwner->SaveSurvivorState();
}

// Exit 버튼 클릭시 실행될 함수
void UUISetting::ExitButtonCallback()
{
	// Start 레벨로 넘겨준다
	UGameplayStatics::OpenLevel(GetWorld(), TEXT("Start"));
}

void UUISetting::VisibleSetting(ESlateVisibility eVisibility)
{
	this->SetVisibility(eVisibility);
}

