// Fill out your copyright notice in the Description page of Project Settings.

#include "UIGameEnding.h"
#include "Components/Button.h"

// 위젯 클래스의 생성자
void UUIGameEnding::NativeConstruct()
{
	Super::NativeConstruct();

	// 위젯 블루프린트의 버튼을 이름을 통해 가져온다
	EndButton = Cast<UButton>(GetWidgetFromName(TEXT("EndButton")));

	// 버튼 클릭시 호출될 델리게이트에 함수를 등록한다
	EndButton->OnClicked.AddDynamic(this, &UUIGameEnding::EndButtonCallback);
}

void UUIGameEnding::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

}

// End 버튼 클릭시 실행될 함수
void UUIGameEnding::EndButtonCallback()
{
	// Start 레벨로 넘겨준다
	UGameplayStatics::OpenLevel(GetWorld(), TEXT("Start"));
}
