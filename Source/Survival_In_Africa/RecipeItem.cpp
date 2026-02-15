// Fill out your copyright notice in the Description page of Project Settings.

#include "RecipeItem.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "RecipeItemData.h"
#include "UIRecipeDescription.h"

// 위젯 클래스의 생성자
void URecipeItem::NativeConstruct()
{
	Super::NativeConstruct();

	// 위젯 블루프린트의 버튼을 이름을 통해 가져온다
	BackImage = Cast<UImage>(GetWidgetFromName(TEXT("Back")));
	NameText = Cast<UTextBlock>(GetWidgetFromName(TEXT("Name")));
	IconImage = Cast<UImage>(GetWidgetFromName(TEXT("Icon")));
	DescriptionText = Cast<UUIRecipeDescription>(GetWidgetFromName(TEXT("UI_RecipeDescription")));

}

void URecipeItem::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	if (BackImage->IsHovered() || NameText->IsHovered() || IconImage->IsHovered())
	{
		if (!DescriptionText->IsVisible())
			DescriptionText->SetVisibility(ESlateVisibility::Visible);
	}
	else
	{
		if (DescriptionText->IsVisible())
			DescriptionText->SetVisibility(ESlateVisibility::Collapsed);
	}
}

void URecipeItem::SetItemName(const FString& strName)
{
	NameText->SetText(FText::FromString(strName));
}

void URecipeItem::SetIconTexture(const FString& strPath)
{
	UTexture2D* IconTex = LoadObject<UTexture2D>(nullptr, *strPath);

	IconImage->SetBrushFromTexture(IconTex);
}

void URecipeItem::SetIconTexture(UTexture2D* pTex)
{
	IconImage->SetBrushFromTexture(pTex);
}

void URecipeItem::SetItemDescription(const FString& strDescription)
{
	DescriptionText->SetItemDescription(strDescription);
}

// BlueprintCallable로 SetData 함수를 선언하여
// 블루프린트에서 Data를 세팅할 수 있게 해준다
void URecipeItem::SetData(class URecipeItemData* Data)
{
	Index = Data->GetItemIndex();
	SetItemName(Data->GetItemName());
	SetIconTexture(Data->GetIconTexture());
	SetItemDescription(Data->GetItemDescription());
}
