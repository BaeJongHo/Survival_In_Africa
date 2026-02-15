// Fill out your copyright notice in the Description page of Project Settings.

#include "InventoryItem.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "InventoryItemData.h"
#include "UIItemDescription.h"

// 위젯 클래스의 생성자
void UInventoryItem::NativeConstruct()
{
	Super::NativeConstruct();

	// 위젯 블루프린트의 버튼을 이름을 통해 가져온다
	BackImage = Cast<UImage>(GetWidgetFromName(TEXT("Back")));
	NameText = Cast<UTextBlock>(GetWidgetFromName(TEXT("Name")));
	CountText = Cast<UTextBlock>(GetWidgetFromName(TEXT("Count")));
	IconImage = Cast<UImage>(GetWidgetFromName(TEXT("Icon")));
	DescriptionText = Cast<UUIItemDescription>(GetWidgetFromName(TEXT("UI_ItemDescription")));

}

void UInventoryItem::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	// 마우스를 아이템에 올려놓았을 때, 아이템 설명 텍스트 창 보이게 설정
	if (BackImage->IsHovered() || NameText->IsHovered() || CountText->IsHovered() || IconImage->IsHovered())
	{
		if (!DescriptionText->IsVisible())
			DescriptionText->SetVisibility(ESlateVisibility::Visible);
	}

	// 그렇지 않은 경우 안보이게 설정
	else
	{
		if (DescriptionText->IsVisible())
			DescriptionText->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void UInventoryItem::SetItemCount(int32 Count)
{
	ItemCount = Count;

	FString strText;
	strText = FString::Printf(TEXT("%d"), ItemCount);

	CountText->SetText(FText::FromString(strText));
}

void UInventoryItem::SetItemName(const FString& strName)
{
	NameText->SetText(FText::FromString(strName));
}

void UInventoryItem::SetIconTexture(const FString& strPath)
{
	UTexture2D* IconTex = LoadObject<UTexture2D>(nullptr, *strPath);

	IconImage->SetBrushFromTexture(IconTex);
}

void UInventoryItem::SetIconTexture(UTexture2D* pTex)
{
	IconImage->SetBrushFromTexture(pTex);
}

void UInventoryItem::SetItemDescription(const FString& strDescription)
{
	DescriptionText->SetItemDescription(strDescription);
}

// BlueprintCallable로 SetData 함수를 선언하여
// 블루프린트에서 Data를 세팅할 수 있게 해준다
void UInventoryItem::SetData(class UInventoryItemData* Data)
{
	Index = Data->GetItemIndex();
	SetItemCount(Data->GetItemCount());
	SetItemName(Data->GetItemName());
	SetIconTexture(Data->GetIconTexture());
	SetItemDescription(Data->GetItemDescription());
}
