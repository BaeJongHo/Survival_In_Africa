// Fill out your copyright notice in the Description page of Project Settings.

#include "Recipe.h"
#include "RecipeItemData.h"
#include "SurvivorController.h"
#include "PlayerSurvivor.h"

void URecipe::NativeConstruct()
{
	Super::NativeConstruct();

	List = Cast<UListView>(GetWidgetFromName(TEXT("RecipeList")));

	// List의 항목 클릭시 실행될 델리게이트에 함수 등록
	List->OnItemDoubleClicked().AddUObject(this, &URecipe::ItemClick);

	InitList();
}

void URecipe::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

}

void URecipe::InitList()
{
	// List에 데이터 추가
	URecipeItemData* GrilledMeat = NewObject<URecipeItemData>(this, URecipeItemData::StaticClass());
	GrilledMeat->SetItemIndex(1);
	GrilledMeat->SetItemName(TEXT("Grilled Meat"));
	GrilledMeat->SetIconTexture(TEXT("Texture2D'/Game/CraftResourcesIcons/Textures/Tex_meat_07.Tex_meat_07'"));
	GrilledMeat->SetItemDescription(TEXT("Necessary Material :\n1 Raw Meat + 1 Branch"));
	List->AddItem(GrilledMeat);

	URecipeItemData* Arrow = NewObject<URecipeItemData>(this, URecipeItemData::StaticClass());
	Arrow->SetItemIndex(7);
	Arrow->SetItemName(TEXT("Arrow"));
	Arrow->SetIconTexture(TEXT("Texture2D'/Game/CraftResourcesIcons/Textures/Tex_tools_06.Tex_tools_06'"));
	Arrow->SetItemDescription(TEXT("Necessary Material :\n2 Zebra Bone"));
	List->AddItem(Arrow);

	URecipeItemData* Leather = NewObject<URecipeItemData>(this, URecipeItemData::StaticClass());
	Leather->SetItemIndex(8);
	Leather->SetItemName(TEXT("Leather"));
	Leather->SetIconTexture(TEXT("Texture2D'/Game/CraftResourcesIcons/Textures/Tex_cloth_07.Tex_cloth_07'"));
	Leather->SetItemDescription(TEXT("Necessary Material :\n3 Deer Leather"));
	List->AddItem(Leather);

	URecipeItemData* HardLeather = NewObject<URecipeItemData>(this, URecipeItemData::StaticClass());
	HardLeather->SetItemIndex(9);
	HardLeather->SetItemName(TEXT("Hard Leather"));
	HardLeather->SetIconTexture(TEXT("Texture2D'/Game/CraftResourcesIcons/Textures/Tex_cloth_03.Tex_cloth_03'"));
	HardLeather->SetItemDescription(TEXT("Necessary Material :\n2 Lion Leather"));
	List->AddItem(HardLeather);

	URecipeItemData* Sunscreen = NewObject<URecipeItemData>(this, URecipeItemData::StaticClass());
	Sunscreen->SetItemIndex(10);
	Sunscreen->SetItemName(TEXT("Sunscreen"));
	Sunscreen->SetIconTexture(TEXT("Texture2D'/Game/CraftResourcesIcons/Textures/Tex_cloth_05.Tex_cloth_05'"));
	Sunscreen->SetItemDescription(TEXT("Necessary Material :\n3 Leather"));
	List->AddItem(Sunscreen);

	URecipeItemData* Cloak = NewObject<URecipeItemData>(this, URecipeItemData::StaticClass());
	Cloak->SetItemIndex(11);
	Cloak->SetItemName(TEXT("Cloak"));
	Cloak->SetIconTexture(TEXT("Texture2D'/Game/CraftResourcesIcons/Textures/Tex_cloth_08.Tex_cloth_08'"));
	Cloak->SetItemDescription(TEXT("Necessary Material :\n1 Leather + 1 Hard Leather"));
	List->AddItem(Cloak);

	URecipeItemData* ArrowBag = NewObject<URecipeItemData>(this, URecipeItemData::StaticClass());
	ArrowBag->SetItemIndex(12);
	ArrowBag->SetItemName(TEXT("Arrow Bag"));
	ArrowBag->SetIconTexture(TEXT("Texture2D'/Game/CraftResourcesIcons/Textures/Tex_container_07.Tex_container_07'"));
	ArrowBag->SetItemDescription(TEXT("Necessary Material :\n2 Leather + 1 Hard Leather"));
	List->AddItem(ArrowBag);

	URecipeItemData* ArmorUp = NewObject<URecipeItemData>(this, URecipeItemData::StaticClass());
	ArmorUp->SetItemIndex(13);
	ArmorUp->SetItemName(TEXT("Armor Up"));
	ArmorUp->SetIconTexture(TEXT("Texture2D'/Game/UI_Asset/Textures/Tex_shield.Tex_shield'"));
	ArmorUp->SetItemDescription(TEXT("Necessary Material :\n2 Hard Leather"));
	List->AddItem(ArmorUp);

	URecipeItemData* AttackUp = NewObject<URecipeItemData>(this, URecipeItemData::StaticClass());
	AttackUp->SetItemIndex(14);
	AttackUp->SetItemName(TEXT("Attack Up"));
	AttackUp->SetIconTexture(TEXT("Texture2D'/Game/UI_Asset/Textures/Tex_sword_02.Tex_sword_02'"));
	AttackUp->SetItemDescription(TEXT("Necessary Material :\n2 Horn"));
	List->AddItem(AttackUp);
}

void URecipe::VisibleRecipe(ESlateVisibility eVisibility)
{
	this->SetVisibility(eVisibility);
}

void URecipe::ItemClick(UObject* obj)
{
	// 클릭된 아이템을 가져온다
	URecipeItemData* pData = Cast<URecipeItemData>(obj);

	if (IsValid(pData))
	{
		// 아이템의 인덱스를 가져온다
		int32 ItemIndex = pData->GetItemIndex();

		// 플레이어의 함수를 호출하기 위해 컨트롤러를 가져온다
		ASurvivorController* SurvivorController = Cast<ASurvivorController>(GetWorld()->GetFirstPlayerController());

		if (IsValid(SurvivorController))
		{
			// 플레이어를 가져온다
			APlayerSurvivor* Survivor = Cast<APlayerSurvivor>(SurvivorController->GetCharacter());

			if (IsValid(Survivor))
			{
				// 아이템 제작에 대한 작업을 시행하는 함수 호출
				Survivor->MakeItem(ItemIndex);
			}
		}
	}
}