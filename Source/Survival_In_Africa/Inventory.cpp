// Fill out your copyright notice in the Description page of Project Settings.

#include "Inventory.h"
#include "InventoryItemData.h"
#include "SurvivorController.h"
#include "PlayerSurvivor.h"

void UInventory::NativeConstruct()
{
	Super::NativeConstruct();

	List = Cast<UListView>(GetWidgetFromName(TEXT("InventoryList")));

	// List의 항목 클릭시 실행될 델리게이트에 함수 등록
	List->OnItemDoubleClicked().AddUObject(this, &UInventory::ItemClick);

	InitList();
}

void UInventory::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

}

void UInventory::InitList()
{
	// List에 데이터 추가
	UInventoryItemData* RawMeat = NewObject<UInventoryItemData>(this, UInventoryItemData::StaticClass());
	RawMeat->SetItemIndex(0);
	RawMeat->SetItemCount(0);
	RawMeat->SetItemName(TEXT("Raw Meat"));
	RawMeat->SetIconTexture(TEXT("Texture2D'/Game/CraftResourcesIcons/Textures/Tex_meat_03.Tex_meat_03'"));
	RawMeat->SetItemDescription(TEXT("Using Item\nHP + 10% , Drop by pig"));
	List->AddItem(RawMeat);

	UInventoryItemData* GrilledMeat = NewObject<UInventoryItemData>(this, UInventoryItemData::StaticClass());
	GrilledMeat->SetItemIndex(1);
	GrilledMeat->SetItemCount(0);
	GrilledMeat->SetItemName(TEXT("Grilled Meat"));
	GrilledMeat->SetIconTexture(TEXT("Texture2D'/Game/CraftResourcesIcons/Textures/Tex_meat_07.Tex_meat_07'"));
	GrilledMeat->SetItemDescription(TEXT("Using and Making Item\nHP + 30%"));
	List->AddItem(GrilledMeat);

	UInventoryItemData* DeerLeather = NewObject<UInventoryItemData>(this, UInventoryItemData::StaticClass());
	DeerLeather->SetItemIndex(2);
	DeerLeather->SetItemCount(0);
	DeerLeather->SetItemName(TEXT("Deer Leather"));
	DeerLeather->SetIconTexture(TEXT("Texture2D'/Game/CraftResourcesIcons/Textures/Tex_leather_03.Tex_leather_03'"));
	DeerLeather->SetItemDescription(TEXT("Material\nDrop by deer"));
	List->AddItem(DeerLeather);

	UInventoryItemData* ZebraBone = NewObject<UInventoryItemData>(this, UInventoryItemData::StaticClass());
	ZebraBone->SetItemIndex(3);
	ZebraBone->SetItemCount(0);
	ZebraBone->SetItemName(TEXT("Zebra Bone"));
	ZebraBone->SetIconTexture(TEXT("Texture2D'/Game/CraftResourcesIcons/Textures/Tex_bone_09.Tex_bone_09'"));
	ZebraBone->SetItemDescription(TEXT("Material\nDrop by zebra"));
	List->AddItem(ZebraBone);

	UInventoryItemData* Branch = NewObject<UInventoryItemData>(this, UInventoryItemData::StaticClass());
	Branch->SetItemIndex(4);
	Branch->SetItemCount(0);
	Branch->SetItemName(TEXT("Branch"));
	Branch->SetIconTexture(TEXT("Texture2D'/Game/CraftResourcesIcons/Textures/Tex_wood_01.Tex_wood_01'"));
	Branch->SetItemDescription(TEXT("Material\nDrop by wolf"));
	List->AddItem(Branch);

	UInventoryItemData* LionLeather = NewObject<UInventoryItemData>(this, UInventoryItemData::StaticClass());
	LionLeather->SetItemIndex(5);
	LionLeather->SetItemCount(0);
	LionLeather->SetItemName(TEXT("Lion Leather"));
	LionLeather->SetIconTexture(TEXT("Texture2D'/Game/CraftResourcesIcons/Textures/Tex_leather_10.Tex_leather_10'"));
	LionLeather->SetItemDescription(TEXT("Material\nDrop by lion"));
	List->AddItem(LionLeather);

	UInventoryItemData* Horn = NewObject<UInventoryItemData>(this, UInventoryItemData::StaticClass());
	Horn->SetItemIndex(6);
	Horn->SetItemCount(0);
	Horn->SetItemName(TEXT("Horn"));
	Horn->SetIconTexture(TEXT("Texture2D'/Game/CraftResourcesIcons/Textures/Tex_bone_06.Tex_bone_06'"));
	Horn->SetItemDescription(TEXT("Material\nDrop by rhinoceros"));
	List->AddItem(Horn);

	UInventoryItemData* Arrow = NewObject<UInventoryItemData>(this, UInventoryItemData::StaticClass());
	Arrow->SetItemIndex(7);
	Arrow->SetItemCount(0);
	Arrow->SetItemName(TEXT("Arrow"));
	Arrow->SetIconTexture(TEXT("Texture2D'/Game/CraftResourcesIcons/Textures/Tex_tools_06.Tex_tools_06'"));
	Arrow->SetItemDescription(TEXT("Making Item\nDamage: Attack power + 20"));
	List->AddItem(Arrow);

	UInventoryItemData* Leather = NewObject<UInventoryItemData>(this, UInventoryItemData::StaticClass());
	Leather->SetItemIndex(8);
	Leather->SetItemCount(0);
	Leather->SetItemName(TEXT("Leather"));
	Leather->SetIconTexture(TEXT("Texture2D'/Game/CraftResourcesIcons/Textures/Tex_cloth_07.Tex_cloth_07'"));
	Leather->SetItemDescription(TEXT("Making Item and Material"));
	List->AddItem(Leather);

	UInventoryItemData* HardLeather = NewObject<UInventoryItemData>(this, UInventoryItemData::StaticClass());
	HardLeather->SetItemIndex(9);
	HardLeather->SetItemCount(0);
	HardLeather->SetItemName(TEXT("Hard Leather"));
	HardLeather->SetIconTexture(TEXT("Texture2D'/Game/CraftResourcesIcons/Textures/Tex_cloth_03.Tex_cloth_03'"));
	HardLeather->SetItemDescription(TEXT("Making Item and Material"));
	List->AddItem(HardLeather);

	UInventoryItemData* Sunscreen = NewObject<UInventoryItemData>(this, UInventoryItemData::StaticClass());
	Sunscreen->SetItemIndex(10);
	Sunscreen->SetItemCount(0);
	Sunscreen->SetItemName(TEXT("Sunscreen"));
	Sunscreen->SetIconTexture(TEXT("Texture2D'/Game/CraftResourcesIcons/Textures/Tex_cloth_05.Tex_cloth_05'"));
	Sunscreen->SetItemDescription(TEXT("Making Item, Only can make 1\nIncrease moisture reduction time"));
	List->AddItem(Sunscreen);

	UInventoryItemData* Cloak = NewObject<UInventoryItemData>(this, UInventoryItemData::StaticClass());
	Cloak->SetItemIndex(11);
	Cloak->SetItemCount(0);
	Cloak->SetItemName(TEXT("Cloak"));
	Cloak->SetIconTexture(TEXT("Texture2D'/Game/CraftResourcesIcons/Textures/Tex_cloth_08.Tex_cloth_08'"));
	Cloak->SetItemDescription(TEXT("Making Item, Only can make 1\nIncrease moisture reduction time"));
	List->AddItem(Cloak);

	UInventoryItemData* ArrowBag = NewObject<UInventoryItemData>(this, UInventoryItemData::StaticClass());
	ArrowBag->SetItemIndex(12);
	ArrowBag->SetItemCount(0);
	ArrowBag->SetItemName(TEXT("Arrow Bag"));
	ArrowBag->SetIconTexture(TEXT("Texture2D'/Game/CraftResourcesIcons/Textures/Tex_container_07.Tex_container_07'"));
	ArrowBag->SetItemDescription(TEXT("Making Item\nCan have more arrows"));
	List->AddItem(ArrowBag);

	UInventoryItemData* ArmorUp = NewObject<UInventoryItemData>(this, UInventoryItemData::StaticClass());
	ArmorUp->SetItemIndex(13);
	ArmorUp->SetItemCount(0);
	ArmorUp->SetItemName(TEXT("Armor Up"));
	ArmorUp->SetIconTexture(TEXT("Texture2D'/Game/UI_Asset/Textures/Tex_shield.Tex_shield'"));
	ArmorUp->SetItemDescription(TEXT("Using and Making Item\nArmor + 10, Use up to 2"));
	List->AddItem(ArmorUp);

	UInventoryItemData* AttackUp = NewObject<UInventoryItemData>(this, UInventoryItemData::StaticClass());
	AttackUp->SetItemIndex(14);
	AttackUp->SetItemCount(0);
	AttackUp->SetItemName(TEXT("Attack Up"));
	AttackUp->SetIconTexture(TEXT("Texture2D'/Game/UI_Asset/Textures/Tex_sword_02.Tex_sword_02'"));
	AttackUp->SetItemDescription(TEXT("Using and Making Item\nAttack power + 10, Use up to 2"));
	List->AddItem(AttackUp);

	UInventoryItemData* Essence = NewObject<UInventoryItemData>(this, UInventoryItemData::StaticClass());
	Essence->SetItemIndex(15);
	Essence->SetItemCount(0);
	Essence->SetItemName(TEXT("Essence"));
	Essence->SetIconTexture(TEXT("Texture2D'/Game/CraftResourcesIcons/Textures/Tex_gemstone_06.Tex_gemstone_06'"));
	Essence->SetItemDescription(TEXT("It is a mysterious essence\nDrop by elephant"));
	List->AddItem(Essence);
}

void UInventory::VisibleInventory(ESlateVisibility eVisibility)
{
	this->SetVisibility(eVisibility);
}

void UInventory::ItemClick(UObject* obj)
{
	// 클릭된 아이템을 가져온다
	UInventoryItemData* pData = Cast<UInventoryItemData>(obj);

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
				// 아이템 사용에 대한 작업을 시행하는 함수 호출
				Survivor->SetPlayerStateUpdate(ItemIndex);
			}
		}
	}
}
