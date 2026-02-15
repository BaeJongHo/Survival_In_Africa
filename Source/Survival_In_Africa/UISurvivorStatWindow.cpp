// Fill out your copyright notice in the Description page of Project Settings.

#include "UISurvivorStatWindow.h"
#include "Components/TextBlock.h"

// 위젯 클래스의 생성자
void UUISurvivorStatWindow::NativeConstruct()
{
	Super::NativeConstruct();

	// 위젯 블루프린트의 텍스트 블럭을 이름을 통해 가져온다
	AttackPower = Cast<UTextBlock>(GetWidgetFromName(TEXT("AttackPower")));
	ArmorPower = Cast<UTextBlock>(GetWidgetFromName(TEXT("ArmorPower")));
	MoistureReduction = Cast<UTextBlock>(GetWidgetFromName(TEXT("MoistureReduction")));
}

void UUISurvivorStatWindow::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

}

// Attack 스탯에 텍스트를 세팅하는 함수
void UUISurvivorStatWindow::SetAttackPower(const FString& strName)
{
	AttackPower->SetText(FText::FromString(strName));
}

// Armor 스탯에 텍스트를 세팅하는 함수
void UUISurvivorStatWindow::SetArmorPower(const FString& strName)
{
	ArmorPower->SetText(FText::FromString(strName));
}

// Moisture Reduction Time에 텍스트를 세팅하는 함수
void UUISurvivorStatWindow::SetMoistureReduction(const FString& strName)
{
	MoistureReduction->SetText(FText::FromString(strName));
}

void UUISurvivorStatWindow::VisibleStat(ESlateVisibility eVisibility)
{
	this->SetVisibility(eVisibility);
}