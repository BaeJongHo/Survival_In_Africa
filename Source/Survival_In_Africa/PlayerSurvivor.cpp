// Fill out your copyright notice in the Description page of Project Settings.

#include "PlayerSurvivor.h"
#include "MainGameMode.h"
#include "SurvivorAnim.h"
#include "Components/WidgetComponent.h"
#include "UISurvivorState.h"
#include "UIGameEnding.h"
#include "Inventory.h"
#include "InventoryItemData.h"
#include "Components/ListView.h"
#include "UIArrowState.h"
#include "SurvivorController.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "HitCameraShake.h"

APlayerSurvivor::APlayerSurvivor()
{
	PrimaryActorTick.bCanEverTick = true;

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Arm = CreateDefaultSubobject<USpringArmComponent>(TEXT("Arm"));
	
	Arm->SetupAttachment(GetMesh());
	Camera->SetupAttachment(Arm);

	GetCapsuleComponent()->SetCollisionProfileName(TEXT("Player"));

	WeaponBox = CreateDefaultSubobject<UBoxComponent>(TEXT("WeaponBox"));
	WeaponBox->SetupAttachment(GetMesh(), TEXT("Sword_Socket"));
	WeaponBox->SetCollisionProfileName(TEXT("PlayerAttack"));
	WeaponBox->SetBoxExtent(FVector(20.f, 20.f, 20.f));

	WeaponBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	bBeginOverlapEnable = true;

	// 블루프린트 클래스를 불러온다
	static ConstructorHelpers::FClassFinder<AProjectileArrow> ProjectileAsset(TEXT("Blueprint'/Game/Player/BPProjectileArrow.BPProjectileArrow_C'"));

	if (ProjectileAsset.Succeeded())
		ProjectileArrowClass = ProjectileAsset.Class;

	MoistureDuration = 0.f;
	MoistureMax = 15.f;

	MoistureUpDuration = 0.f;
	MoistureUpMax = 0.5f;

	MoistureDeathEnable = true;

	SunscreenAble = true;
	CloakAble = true;

	bMoistureUp = false;

	bAttack = false;

	bMotionEnable = true;

	static ConstructorHelpers::FObjectFinder<USoundWave> MakingSoundAsset(TEXT("SoundWave'/Game/Audio_Asset/Environment/PickUp.PickUp'"));

	if (MakingSoundAsset.Succeeded())
		MakingSound = MakingSoundAsset.Object;

	static ConstructorHelpers::FObjectFinder<USoundWave> UnMakingSoundAsset(TEXT("SoundWave'/Game/Variety_Audio_Asset/UnMakingSound.UnMakingSound'"));

	if (UnMakingSoundAsset.Succeeded())
		UnMakingSound = UnMakingSoundAsset.Object;

	static ConstructorHelpers::FObjectFinder<USoundWave> SwordSlashSoundAsset(TEXT("SoundWave'/Game/Variety_Audio_Asset/SwordSlashSound.SwordSlashSound'"));

	if (SwordSlashSoundAsset.Succeeded())
		SwordSlashSound = SwordSlashSoundAsset.Object;

	static ConstructorHelpers::FObjectFinder<USoundWave> RawMeatEatingSoundAsset(TEXT("SoundWave'/Game/Variety_Audio_Asset/RawMeatEatingSound.RawMeatEatingSound'"));

	if (RawMeatEatingSoundAsset.Succeeded())
		RawMeatEatingSound = RawMeatEatingSoundAsset.Object;

	static ConstructorHelpers::FObjectFinder<USoundWave> GrilledMeatEatingSoundAsset(TEXT("SoundWave'/Game/Variety_Audio_Asset/GrilledMeatEatingSound.GrilledMeatEatingSound'"));

	if (GrilledMeatEatingSoundAsset.Succeeded())
		GrilledMeatEatingSound = GrilledMeatEatingSoundAsset.Object;

	static ConstructorHelpers::FObjectFinder<USoundWave> ArmorUpSoundAsset(TEXT("SoundWave'/Game/Variety_Audio_Asset/ArmorUpSound.ArmorUpSound'"));

	if (ArmorUpSoundAsset.Succeeded())
		ArmorUpSound = ArmorUpSoundAsset.Object;

	static ConstructorHelpers::FObjectFinder<USoundWave> AttackUpSoundAsset(TEXT("SoundWave'/Game/Variety_Audio_Asset/AttackUpSound.AttackUpSound'"));

	if (AttackUpSoundAsset.Succeeded())
		AttackUpSound = AttackUpSoundAsset.Object;

	static ConstructorHelpers::FObjectFinder<USoundWave> WaterDrainSoundAsset(TEXT("SoundWave'/Game/Variety_Audio_Asset/WaterDrainSound.WaterDrainSound'"));

	if (WaterDrainSoundAsset.Succeeded())
		WaterDrainSound = WaterDrainSoundAsset.Object;

	static ConstructorHelpers::FObjectFinder<USoundWave> HitSoundAsset(TEXT("SoundWave'/Game/Variety_Audio_Asset/HitSound.HitSound'"));

	if (HitSoundAsset.Succeeded())
		HitSound = HitSoundAsset.Object;

	static ConstructorHelpers::FObjectFinder<USoundWave> DeathSoundAsset(TEXT("SoundWave'/Game/Variety_Audio_Asset/DeathSound.DeathSound'"));

	if (DeathSoundAsset.Succeeded())
		DeathSound = DeathSoundAsset.Object;

	static ConstructorHelpers::FObjectFinder<USoundWave> WeaponChangeSoundAsset(TEXT("SoundWave'/Game/Variety_Audio_Asset/WeaponChangeSound.WeaponChangeSound'"));

	if (WeaponChangeSoundAsset.Succeeded())
		WeaponChangeSound = WeaponChangeSoundAsset.Object;

	static ConstructorHelpers::FObjectFinder<USoundWave> OpenSoundAsset(TEXT("SoundWave'/Game/Audio_Asset/Button/ClickButtonOn.ClickButtonOn'"));

	if (OpenSoundAsset.Succeeded())
		OpenSound = OpenSoundAsset.Object;
}

void APlayerSurvivor::BeginPlay()
{
	Super::BeginPlay();
	
	SurvivorAnim = Cast<USurvivorAnim>(GetMesh()->GetAnimInstance());

	// 델리게이트에 생성한 함수 등록
	WeaponBox->OnComponentBeginOverlap.AddDynamic(this, &APlayerSurvivor::WeaponBeginOverlap);
	WeaponBox->OnComponentEndOverlap.AddDynamic(this, &APlayerSurvivor::WeaponEndOverlap);

	// 현재 월드의 게임 모드를 받아온다
	AMainGameMode* GameMode = Cast<AMainGameMode>(GetWorld()->GetAuthGameMode());

	// 게임 모드에서 위젯을 받아온다
	SurvivorStateWidget = GameMode->GetSurvivorStateWidget();

	SurvivorBar = SurvivorStateWidget->GetSurvivorBar();
	Inventory = SurvivorStateWidget->GetInventory();
	List = Inventory->GetList();
	Recipe = SurvivorStateWidget->GetRecipe();
	Setting = SurvivorStateWidget->GetSetting();
	ArrowState = SurvivorStateWidget->GetArrowState();
	AttackState = SurvivorStateWidget->GetAttackState();
	DiedMessage = SurvivorStateWidget->GetDiedMessage();
	SurvivorStatWindow = SurvivorStateWidget->GetSurvivorStatWindow();
	
	UMainGameInstance* GameInst = GetGameInstance<UMainGameInstance>();

	const FSurvivorInfo* pSurvivorInfo = GameInst->FindSurvivorInfo(TEXT("Survivor"));

	// 새로운 게임을 시작할 때
	if (!GameInst->GetContinueGame())
	{
		// 플레이어를 기본 정보로 설정
		if (pSurvivorInfo)
		{
			SurvivorState.fAttack = pSurvivorInfo->Attack;
			SurvivorState.fArmor = pSurvivorInfo->Armor;
			SurvivorState.iHP = pSurvivorInfo->HP;
			SurvivorState.iHPMax = pSurvivorInfo->HPMax;
			SurvivorState.iMoisture = pSurvivorInfo->Moisture;
			SurvivorState.iMoistureMax = pSurvivorInfo->MoistureMax;
			SurvivorState.iArrowNumMax = pSurvivorInfo->ArrowNumMax;
		}
	}

	// 저장된 게임을 시작할 때
	else
	{
		// 저장된 sav 파일을 가져온다
		USaveSurvivorState* LoadGameInstance = Cast<USaveSurvivorState>(UGameplayStatics::CreateSaveGameObject(USaveSurvivorState::StaticClass()));
		LoadGameInstance = Cast<USaveSurvivorState>(UGameplayStatics::LoadGameFromSlot(LoadGameInstance->SaveSlotName, LoadGameInstance->UserIndex));
		
		// 플레이어를 저장된 정보로 설정
		if (pSurvivorInfo)
		{
			SurvivorState.fAttack = LoadGameInstance->Attack;
			SurvivorState.fArmor = LoadGameInstance->Armor;
			SurvivorState.iHP = LoadGameInstance->HP;
			SurvivorState.iHPMax = pSurvivorInfo->HPMax;
			SurvivorState.iMoisture = LoadGameInstance->Moisture;
			SurvivorState.iMoistureMax = pSurvivorInfo->MoistureMax;
			MoistureMax = LoadGameInstance->MoistureMax;
			SurvivorState.iArrowNumMax = LoadGameInstance->ArrowNumMax;
		}
		
		// 저장된 인벤토리 항목들을 불러온다
		Cast<UInventoryItemData>(List->GetItemAt(0))->SetItemCount(LoadGameInstance->RawMeatCount);
		Cast<UInventoryItemData>(List->GetItemAt(1))->SetItemCount(LoadGameInstance->GrilledMeatCount);
		Cast<UInventoryItemData>(List->GetItemAt(2))->SetItemCount(LoadGameInstance->DearLeatherCount);
		Cast<UInventoryItemData>(List->GetItemAt(3))->SetItemCount(LoadGameInstance->ZebraBoneCount);
		Cast<UInventoryItemData>(List->GetItemAt(4))->SetItemCount(LoadGameInstance->BranchCount);
		Cast<UInventoryItemData>(List->GetItemAt(5))->SetItemCount(LoadGameInstance->LionLeatherCount);
		Cast<UInventoryItemData>(List->GetItemAt(6))->SetItemCount(LoadGameInstance->HornCount);
		Cast<UInventoryItemData>(List->GetItemAt(7))->SetItemCount(LoadGameInstance->ArrowCount);
		Cast<UInventoryItemData>(List->GetItemAt(8))->SetItemCount(LoadGameInstance->LeatherCount);
		Cast<UInventoryItemData>(List->GetItemAt(9))->SetItemCount(LoadGameInstance->HardLeatherCount);
		Cast<UInventoryItemData>(List->GetItemAt(10))->SetItemCount(LoadGameInstance->SunscreenCount);
		Cast<UInventoryItemData>(List->GetItemAt(11))->SetItemCount(LoadGameInstance->CloakCount);
		Cast<UInventoryItemData>(List->GetItemAt(12))->SetItemCount(LoadGameInstance->ArrowBagCount);
		Cast<UInventoryItemData>(List->GetItemAt(13))->SetItemCount(LoadGameInstance->ArmorUpCount);
		Cast<UInventoryItemData>(List->GetItemAt(14))->SetItemCount(LoadGameInstance->AttackUpCount);
		Cast<UInventoryItemData>(List->GetItemAt(15))->SetItemCount(LoadGameInstance->EssenceCount);
	}

	if (IsValid(SurvivorBar))
	{
		// 체력 게이지와 수분 게이지를 설정한다
		SurvivorBar->SetHP(SurvivorState.iHP / (float)SurvivorState.iHPMax);
		SurvivorBar->SetMoisture(SurvivorState.iMoisture / (float)SurvivorState.iMoistureMax);
	}

	if (IsValid(ArrowState))
	{
		UInventoryItemData* Arrow = Cast<UInventoryItemData>(List->GetItemAt(7));

		ArrowState->SetArrowNum(Arrow->GetItemCount());
		ArrowState->SetArrowNumMax(SurvivorState.iArrowNumMax);
	}

	// BeginPlay 함수에서 스탯 창 초기화
	if (IsValid(SurvivorStatWindow))
	{
		SurvivorStatWindow->SetAttackPower(FString::Printf(TEXT("%d"), (int32)SurvivorState.fAttack));
		SurvivorStatWindow->SetArmorPower(FString::Printf(TEXT("%d"), (int32)SurvivorState.fArmor));
		SurvivorStatWindow->SetMoistureReduction(FString::Printf(TEXT("%d"), (int32)MoistureMax));
	}

	SurvivorController = Cast<ASurvivorController>(GetWorld()->GetFirstPlayerController());
}

void APlayerSurvivor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// 인벤토리 창이 떠있으면 Input Mode를 GameAndUI로 설정한다
	if (Inventory->IsVisible())
		SurvivorController->SetInputModeGameAndUI();

	// 레시피 창이 떠있으면 Input Mode를 GameAndUI로 설정한다
	else if (Recipe->IsVisible())
		SurvivorController->SetInputModeGameAndUI();

	//  설정창이 떠있으면 Input Mode를 GameAndUI로 설정한다
	else if (Setting->IsVisible())
		SurvivorController->SetInputModeGameAndUI();

	// 화면에 아무것도 없으면 Input Mode를 GameOnly로 설정한다
	else
		SurvivorController->SetInputModeGameOnly();

	if (bMoistureUp)
	{
		MoistureUpDuration += DeltaTime;

		// 오아시스에 있을 시에 수분 게이지 증가
		if (MoistureUpDuration >= MoistureUpMax)
		{
			MoistureUpDuration = 0.f;

			SurvivorState.iMoisture += 5;

			// 수분이 100보다 클시에 100으로 설정
			if (SurvivorState.iMoisture > 100)
				SurvivorState.iMoisture = 100;
			else
				UGameplayStatics::PlaySoundAtLocation(this, WaterDrainSound, GetActorLocation());

			SurvivorBar->SetMoisture(SurvivorState.iMoisture / (float)SurvivorState.iMoistureMax);
		}

		MoistureDuration = 0.f;
	}
	else
	{
		MoistureDuration += DeltaTime;

		// 오아시스에 있지 않을 시에 시간이 지남에 따라 수분 게이지 감소
		if (MoistureDuration >= MoistureMax)
		{
			MoistureDuration = 0.f;

			SurvivorState.iMoisture -= 10;

			// 수분이 0보다 작을 시에 0으로 설정
			if (SurvivorState.iMoisture <= 0)
				SurvivorState.iMoisture = 0;

			SurvivorBar->SetMoisture(SurvivorState.iMoisture / (float)SurvivorState.iMoistureMax);
		}

		// 수분 게이지가 0이 되면 플레이어 사망
		if (SurvivorState.iMoisture <= 0)
		{
			if (IsValid(SurvivorAnim))
			{
				if (MoistureDeathEnable)
				{
					bMotionEnable = false;

					DiedMessage->SetVisibility(ESlateVisibility::Visible);

					GetCapsuleComponent()->SetCollisionProfileName(TEXT("SurvivorDeath"));

					UGameplayStatics::PlaySoundAtLocation(this, DeathSound, GetActorLocation());
					SurvivorAnim->SurvivorDeath();
					MoistureDeathEnable = false;
				}
			}
		}
	}
}

void APlayerSurvivor::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	PlayerInputComponent->BindAxis(TEXT("MoveSide"), this, &APlayerSurvivor::MoveSide);
	PlayerInputComponent->BindAxis(TEXT("MoveFront"), this, &APlayerSurvivor::MoveFront);
	PlayerInputComponent->BindAxis(TEXT("RotationZ"), this, &APlayerSurvivor::RotationZ);

	PlayerInputComponent->BindAction(TEXT("Jump"), EInputEvent::IE_Pressed, this, &APlayerSurvivor::JumpKey);
	PlayerInputComponent->BindAction(TEXT("Normal"), EInputEvent::IE_Pressed, this, &APlayerSurvivor::NormalSwitch);
	PlayerInputComponent->BindAction(TEXT("Sword"), EInputEvent::IE_Pressed, this, &APlayerSurvivor::SwordSwitch);
	PlayerInputComponent->BindAction(TEXT("Bow"), EInputEvent::IE_Pressed, this, &APlayerSurvivor::BowSwitch);
	PlayerInputComponent->BindAction(TEXT("Attack"), EInputEvent::IE_Pressed, this, &APlayerSurvivor::Attack);
	PlayerInputComponent->BindAction(TEXT("OpenInventory"), EInputEvent::IE_Pressed, this, &APlayerSurvivor::OpenInventory);
	PlayerInputComponent->BindAction(TEXT("OpenRecipe"), EInputEvent::IE_Pressed, this, &APlayerSurvivor::OpenRecipe);
	PlayerInputComponent->BindAction(TEXT("OpenSetting"), EInputEvent::IE_Pressed, this, &APlayerSurvivor::OpenSetting);
	PlayerInputComponent->BindAction(TEXT("OpenStat"), EInputEvent::IE_Pressed, this, &APlayerSurvivor::OpenStat);

}

float APlayerSurvivor::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent,
	class AController* EventInstigator, AActor* DamageCauser)
{
	float fDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	int32 Damage = (int32)(DamageAmount - SurvivorState.fArmor);

	if (Damage <= 0)
		Damage = 0;

	// 현재 체력에서 Damage의 크기만큼 감소시킨다
	SurvivorState.iHP -= Damage;

	// 만약 HP가 0보다 작아진다면 Death 모션 적용
	if (SurvivorState.iHP <= 0)
	{
		bMotionEnable = false;

		SurvivorState.iHP = 0;

		DiedMessage->SetVisibility(ESlateVisibility::Visible);

		GetCapsuleComponent()->SetCollisionProfileName(TEXT("SurvivorDeath"));

		if (IsValid(SurvivorAnim))
		{
			UGameplayStatics::PlaySoundAtLocation(this, DeathSound, GetActorLocation());
			SurvivorAnim->SurvivorDeath();
		}
	}

	// 플레이어 HP 게이지 세팅
	if (IsValid(SurvivorBar))
		SurvivorBar->SetHP(SurvivorState.iHP / (float)SurvivorState.iHPMax);

	// Hit 사운드 재생
	UGameplayStatics::PlaySoundAtLocation(this, HitSound, GetActorLocation(), 0.6f, 1.f, 0.3f);

	// Camera Shake 실행
	SurvivorController->ClientPlayCameraShake(UHitCameraShake::StaticClass(), 1.f, ECameraAnimPlaySpace::CameraLocal);

	return fDamage;
}

// 플레이어의 데이터 저장
void APlayerSurvivor::SaveSurvivorState()
{
	USaveSurvivorState* SaveGameInstance = Cast<USaveSurvivorState>(UGameplayStatics::CreateSaveGameObject(USaveSurvivorState::StaticClass()));
	
	SaveGameInstance->SaveGameExist = true;

	// 플레이어 상태 저장
	SaveGameInstance->HP = SurvivorState.iHP;
	SaveGameInstance->Moisture = SurvivorState.iMoisture;
	SaveGameInstance->MoistureMax = MoistureMax;
	SaveGameInstance->ArrowNumMax = SurvivorState.iArrowNumMax;
	SaveGameInstance->Armor = SurvivorState.fArmor;
	SaveGameInstance->Attack = SurvivorState.fAttack;
	SaveGameInstance->SurvivorLocation = GetActorLocation();

	// 인벤토리 아이템 저장
	SaveGameInstance->RawMeatCount = Cast<UInventoryItemData>(List->GetItemAt(0))->GetItemCount();
	SaveGameInstance->GrilledMeatCount = Cast<UInventoryItemData>(List->GetItemAt(1))->GetItemCount();
	SaveGameInstance->DearLeatherCount = Cast<UInventoryItemData>(List->GetItemAt(2))->GetItemCount();
	SaveGameInstance->ZebraBoneCount = Cast<UInventoryItemData>(List->GetItemAt(3))->GetItemCount();
	SaveGameInstance->BranchCount = Cast<UInventoryItemData>(List->GetItemAt(4))->GetItemCount();
	SaveGameInstance->LionLeatherCount = Cast<UInventoryItemData>(List->GetItemAt(5))->GetItemCount();
	SaveGameInstance->HornCount = Cast<UInventoryItemData>(List->GetItemAt(6))->GetItemCount();
	SaveGameInstance->ArrowCount = Cast<UInventoryItemData>(List->GetItemAt(7))->GetItemCount();
	SaveGameInstance->LeatherCount = Cast<UInventoryItemData>(List->GetItemAt(8))->GetItemCount();
	SaveGameInstance->HardLeatherCount = Cast<UInventoryItemData>(List->GetItemAt(9))->GetItemCount();
	SaveGameInstance->SunscreenCount = Cast<UInventoryItemData>(List->GetItemAt(10))->GetItemCount();
	SaveGameInstance->CloakCount = Cast<UInventoryItemData>(List->GetItemAt(11))->GetItemCount();
	SaveGameInstance->ArrowBagCount = Cast<UInventoryItemData>(List->GetItemAt(12))->GetItemCount();
	SaveGameInstance->ArmorUpCount = Cast<UInventoryItemData>(List->GetItemAt(13))->GetItemCount();
	SaveGameInstance->AttackUpCount = Cast<UInventoryItemData>(List->GetItemAt(14))->GetItemCount();
	SaveGameInstance->EssenceCount = Cast<UInventoryItemData>(List->GetItemAt(15))->GetItemCount();

	UGameplayStatics::SaveGameToSlot(SaveGameInstance, SaveGameInstance->SaveSlotName, SaveGameInstance->UserIndex);
}

void APlayerSurvivor::MoveFront(float fScale)
{
	if (!bMotionEnable)
		return;

	if (IsValid(SurvivorAnim))
	{
		if (bAttack && SurvivorAnim->GetState() == (uint8)EState::Sword)
			fScale = 0.8f * fScale;
		else if (bAttack && SurvivorAnim->GetState() == (uint8)EState::Bow)
			fScale = 0.f;
	}

	// 포워드 벡터를 이용해 앞, 뒤로 이동
	if (fScale > 0.f)
	{
		if (IsValid(SurvivorAnim))
		{
			// 플레이어가 Normal 상태일 때, 이동속도 증가
			if (SurvivorAnim->GetState() == (uint8)EState::Normal)
				AddMovementInput(GetActorForwardVector(), fScale);
			else
				AddMovementInput(GetActorForwardVector(), (0.8 * fScale));
		}
	}
	else if (fScale < 0.f)
	{
		if (IsValid(SurvivorAnim))
		{
			// 플레이어가 Normal 상태일 때, 이동속도 증가
			if (SurvivorAnim->GetState() == (uint8)EState::Normal)
				AddMovementInput(GetActorForwardVector(), (0.8 *fScale));
			else
				AddMovementInput(GetActorForwardVector(), (0.64f * fScale));
		}
	}

	if (IsValid(SurvivorAnim))
	{
		if (fScale > 0.f)
			SurvivorAnim->SetMoveDir(EDir::Front); // 플레이어의 움직임에 따라 Dir 변수에 값을 적용하는 함수
		else if (fScale < 0.f)
			SurvivorAnim->SetMoveDir(EDir::Back);
	}
}

void APlayerSurvivor::MoveSide(float fScale)
{
	if (!bMotionEnable)
		return;

	if (IsValid(SurvivorAnim))
	{
		if (bAttack && SurvivorAnim->GetState() == (uint8)EState::Sword)
			fScale = 0.8f * fScale;
		else if (bAttack && SurvivorAnim->GetState() == (uint8)EState::Bow)
			fScale = 0.f;
	}

	// 라이트 벡터를 이용해 오른쪽, 왼쪽으로 이동
	if (IsValid(SurvivorAnim))
	{
		// 플레이어가 Normal 상태일 때, 이동속도 증가
		if (SurvivorAnim->GetState() == (uint8)EState::Normal)
			AddMovementInput(GetActorRightVector(), (0.8f * fScale));
		else
			AddMovementInput(GetActorRightVector(), (0.64f * fScale));

	}

	if (IsValid(SurvivorAnim))
	{
		if (fScale > 0.f)
			SurvivorAnim->SetMoveDir(EDir::Right);
		else if (fScale < 0.f)
			SurvivorAnim->SetMoveDir(EDir::Left);
	}
}

void APlayerSurvivor::RotationZ(float fScale)
{
	if (!bMotionEnable)
		return;

	AddControllerYawInput(fScale);
}

void APlayerSurvivor::JumpKey()
{
	if (!bMotionEnable)
		return;

	if (IsValid(SurvivorAnim))
	{
		SurvivorAnim->Jump();
	}

	Jump();
}

void APlayerSurvivor::Attack()
{
	if (!bMotionEnable)
		return;

	if (IsValid(SurvivorAnim))
	{
		SurvivorAnim->Attack();
	}
}

void APlayerSurvivor::NormalSwitch()
{
	if (!bMotionEnable)
		return;

	if (IsValid(SurvivorAnim))
	{
		if (SurvivorAnim->GetState() == (uint8)EState::Normal)
			return;

		AttackState->SetIconTexture(TEXT("Texture2D'/Game/Icon/Hand.Hand'"));
		UGameplayStatics::PlaySoundAtLocation(this, WeaponChangeSound, GetActorLocation(), 1.5f);
		SurvivorAnim->SetState(EState::Normal);
	}
}

void APlayerSurvivor::SwordSwitch()
{
	if (!bMotionEnable)
		return;

	if (IsValid(SurvivorAnim))
	{
		if (SurvivorAnim->GetState() == (uint8)EState::Sword)
			return;

		AttackState->SetIconTexture(TEXT("Texture2D'/Game/Icon/Sword.Sword'"));
		UGameplayStatics::PlaySoundAtLocation(this, WeaponChangeSound, GetActorLocation(), 1.5f);
		SurvivorAnim->SetState(EState::Sword);
	}
}

void APlayerSurvivor::BowSwitch()
{
	if (!bMotionEnable)
		return;

	if (IsValid(SurvivorAnim))
	{
		if (SurvivorAnim->GetState() == (uint8)EState::Bow)
			return;

		AttackState->SetIconTexture(TEXT("Texture2D'/Game/Icon/Bow.Bow'"));
		UGameplayStatics::PlaySoundAtLocation(this, WeaponChangeSound, GetActorLocation(), 1.5f);
		SurvivorAnim->SetState(EState::Bow);
	}
}

// 인벤토리를 여는 함수
void APlayerSurvivor::OpenInventory()
{	
	if (!bMotionEnable)
		return;

	if (Inventory->IsVisible())
		Inventory->VisibleInventory(ESlateVisibility::Collapsed);
	else
		Inventory->VisibleInventory(ESlateVisibility::Visible);

	UGameplayStatics::PlaySound2D(this, OpenSound);
}

// 제작창을 여는 함수
void APlayerSurvivor::OpenRecipe()
{
	if (!bMotionEnable)
		return;

	if (Recipe->IsVisible())
		Recipe->VisibleRecipe(ESlateVisibility::Collapsed);
	else
		Recipe->VisibleRecipe(ESlateVisibility::Visible);

	UGameplayStatics::PlaySound2D(this, OpenSound);
}

// 메뉴창을 여는 함수
void APlayerSurvivor::OpenSetting()
{
	if (!bMotionEnable)
		return;

	// 보일 때는 안보이게 만든다
	if (Setting->IsVisible())
		Setting->VisibleSetting(ESlateVisibility::Collapsed);
	
	// 안보일때는 보이게 만든다
	else
		Setting->VisibleSetting(ESlateVisibility::Visible);

	UGameplayStatics::PlaySound2D(this, OpenSound);
}

// 스탯창을 여는 함수
void APlayerSurvivor::OpenStat()
{
	if (!bMotionEnable)
		return;

	// 보일 때는 안보이게 만든다
	if (SurvivorStatWindow->IsVisible())
		SurvivorStatWindow->VisibleStat(ESlateVisibility::Collapsed);

	// 안보일때는 보이게 만든다
	else
		SurvivorStatWindow->VisibleStat(ESlateVisibility::Visible);

	UGameplayStatics::PlaySound2D(this, OpenSound);
}

bool APlayerSurvivor::GetEndingEnable()
{
	UInventoryItemData* Essence = Cast<UInventoryItemData>(List->GetItemAt(15));

	return (Essence->GetItemCount() > 0);
}

// 아이템 사용시 플레이어의 상태를 업데이트하는 함수
void APlayerSurvivor::SetPlayerStateUpdate(int32 Index)
{
	// 넘겨받은 인덱스에 해당하는 아이템을 가져온다
	UInventoryItemData* Data = Cast<UInventoryItemData>(List->GetItemAt(Index));

	switch (Index)
	{
	case 0:
		// 생고기
		if (Data->GetItemCount() > 0)
		{
			SurvivorState.iHP += 10;
			if (SurvivorState.iHP >= 100)
				SurvivorState.iHP = 100;

			Data->SetItemCount(Data->GetItemCount() - 1);

			UGameplayStatics::PlaySoundAtLocation(this, RawMeatEatingSound, GetActorLocation(), 4.f);
		}
		break;
	case 1:
		// 구운고기
		if (Data->GetItemCount() > 0)
		{
			SurvivorState.iHP += 30;
			if (SurvivorState.iHP >= 100)
				SurvivorState.iHP = 100;

			Data->SetItemCount(Data->GetItemCount() - 1);

			UGameplayStatics::PlaySoundAtLocation(this, GrilledMeatEatingSound, GetActorLocation(), 3.f);
		}
		break;
	case 13:
		// Armor Up
		if (Data->GetItemCount() > 0)
		{
			SurvivorState.fArmor += 10.f;

			// 방어력은 20을 넘지 못한다
			if (SurvivorState.fArmor > 20.f)
				SurvivorState.fArmor = 20.f;
			else
				UGameplayStatics::PlaySoundAtLocation(this, ArmorUpSound, GetActorLocation(), 3.5f);

			// 스탯 창을 초기화한다
			if (IsValid(SurvivorStatWindow))
				SurvivorStatWindow->SetArmorPower(FString::Printf(TEXT("%d"), (int32)SurvivorState.fArmor));

			Data->SetItemCount(Data->GetItemCount() - 1);
		}
		break;
	case 14:
		// Attack Up
		if (Data->GetItemCount() > 0)
		{
			SurvivorState.fAttack += 10.f;

			// 공격력은 30을 넘지 못한다
			if (SurvivorState.fAttack > 30.f)
				SurvivorState.fAttack = 30.f;
			else
				UGameplayStatics::PlaySoundAtLocation(this, AttackUpSound, GetActorLocation(), 0.5f, 1.f, 0.5f);

			// 스탯 창을 초기화한다
			if (IsValid(SurvivorStatWindow))
				SurvivorStatWindow->SetAttackPower(FString::Printf(TEXT("%d"), (int32)SurvivorState.fAttack));

			Data->SetItemCount(Data->GetItemCount() - 1);
		}
		break;
	}

	// List 업데이트
	List->RegenerateAllEntries();

	// 생고기나 구운고기를 먹으면 플레이어의 HP가 달라지기 때문에 SetHP 함수 호출
	if (IsValid(SurvivorBar))
		SurvivorBar->SetHP(SurvivorState.iHP / (float)SurvivorState.iHPMax);
}

// 제작창 항목 클릭시 실행될 함수
void APlayerSurvivor::MakeItem(int32 Index)
{
	bool bMakeItem = false;

	// 구운 고기
	if (Index == 1)
	{
		UInventoryItemData* RawMeat = Cast<UInventoryItemData>(List->GetItemAt(0));
		UInventoryItemData* Branch = Cast<UInventoryItemData>(List->GetItemAt(4));
		UInventoryItemData* GrilledMeat = Cast<UInventoryItemData>(List->GetItemAt(1));

		if (RawMeat->GetItemCount() >= 1 && Branch->GetItemCount() >= 1)
		{
			GrilledMeat->SetItemCount(GrilledMeat->GetItemCount() + 1);
			RawMeat->SetItemCount(RawMeat->GetItemCount() - 1);
			Branch->SetItemCount(Branch->GetItemCount() - 1);
			bMakeItem = true;
		}
	}
	// 화살
	else if (Index == 7)
	{
		UInventoryItemData* ZebraBone = Cast<UInventoryItemData>(List->GetItemAt(3));
		UInventoryItemData* Arrow = Cast<UInventoryItemData>(List->GetItemAt(7));

		// 가질 수 있는 화살 개수보다 적을 시 화살 제작 가능
		if (SurvivorState.iArrowNumMax > Arrow->GetItemCount())
		{
			if (ZebraBone->GetItemCount() >= 2)
			{
				Arrow->SetItemCount(Arrow->GetItemCount() + 1);
				ZebraBone->SetItemCount(ZebraBone->GetItemCount() - 2);
				bMakeItem = true;

				if (IsValid(ArrowState))
					ArrowState->SetArrowNum(Arrow->GetItemCount());
			}
		}
	}
	// 가죽
	else if (Index == 8)
	{
		UInventoryItemData* DeerLeather = Cast<UInventoryItemData>(List->GetItemAt(2));
		UInventoryItemData* Leather = Cast<UInventoryItemData>(List->GetItemAt(8));

		if (DeerLeather->GetItemCount() >= 3)
		{
			Leather->SetItemCount(Leather->GetItemCount() + 1);
			DeerLeather->SetItemCount(DeerLeather->GetItemCount() - 3);
			bMakeItem = true;
		}
	}
	// 강화 가죽
	else if (Index == 9)
	{
		UInventoryItemData* LionLeather = Cast<UInventoryItemData>(List->GetItemAt(5));
		UInventoryItemData* HardLeather = Cast<UInventoryItemData>(List->GetItemAt(9));

		if (LionLeather->GetItemCount() >= 2)
		{
			HardLeather->SetItemCount(HardLeather->GetItemCount() + 1);
			LionLeather->SetItemCount(LionLeather->GetItemCount() - 2);
			bMakeItem = true;
		}
	}
	// 햇빛 가리개
	else if (Index == 10)
	{
		UInventoryItemData* Sunscreen = Cast<UInventoryItemData>(List->GetItemAt(10));

		if (Sunscreen->GetItemCount() == 0)
		{
			UInventoryItemData* Leather = Cast<UInventoryItemData>(List->GetItemAt(8));

			if (Leather->GetItemCount() >= 3)
			{
				Sunscreen->SetItemCount(1);
				Leather->SetItemCount(Leather->GetItemCount() - 3);
				bMakeItem = true;

				// 수분 게이지 줄어드는 속도 감소
				MoistureMax *= 2.f;

				// 스탯 창을 초기화해준다
				if (IsValid(SurvivorStatWindow))
					SurvivorStatWindow->SetMoistureReduction(FString::Printf(TEXT("%d"), (int32)MoistureMax));
			}
		}
	}
	// 망토
	else if (Index == 11)
	{
		UInventoryItemData* Cloak = Cast<UInventoryItemData>(List->GetItemAt(11));

		if (Cloak->GetItemCount() == 0)
		{
			UInventoryItemData* Leather = Cast<UInventoryItemData>(List->GetItemAt(8));
			UInventoryItemData* HardLeather = Cast<UInventoryItemData>(List->GetItemAt(9));

			if (Leather->GetItemCount() >= 1 && HardLeather->GetItemCount() >= 1)
			{
				Cloak->SetItemCount(1);
				Leather->SetItemCount(Leather->GetItemCount() - 1);
				HardLeather->SetItemCount(HardLeather->GetItemCount() - 1);
				bMakeItem = true;

				// 수분 게이지 줄어드는 속도 감소
				MoistureMax *= 2.f;

				// 스탯 창을 초기화해준다
				if (IsValid(SurvivorStatWindow))
					SurvivorStatWindow->SetMoistureReduction(FString::Printf(TEXT("%d"), (int32)MoistureMax));
			}
		}
	}
	// 화살통
	else if (Index == 12)
	{
		UInventoryItemData* Leather = Cast<UInventoryItemData>(List->GetItemAt(8));
		UInventoryItemData* HardLeather = Cast<UInventoryItemData>(List->GetItemAt(9));
		UInventoryItemData* ArrowBag = Cast<UInventoryItemData>(List->GetItemAt(12));

		if (Leather->GetItemCount() >= 2 && HardLeather->GetItemCount() >= 1)
		{
			ArrowBag->SetItemCount(ArrowBag->GetItemCount() + 1);
			Leather->SetItemCount(Leather->GetItemCount() - 2);
			HardLeather->SetItemCount(HardLeather->GetItemCount() - 1);
			bMakeItem = true;
			
			SurvivorState.iArrowNumMax += 10;

			if (IsValid(ArrowState))
				ArrowState->SetArrowNumMax(SurvivorState.iArrowNumMax);
		}
	}
	// Armor Up
	else if (Index == 13)
	{
		// 방어력이 20을 넘으면 더이상 아이템을 못만든다
		if (SurvivorState.fArmor < 20.f)
		{
			UInventoryItemData* HardLeather = Cast<UInventoryItemData>(List->GetItemAt(9));
			UInventoryItemData* ArmorUp = Cast<UInventoryItemData>(List->GetItemAt(13));

			if (HardLeather->GetItemCount() >= 2)
			{
				ArmorUp->SetItemCount(ArmorUp->GetItemCount() + 1);
				HardLeather->SetItemCount(HardLeather->GetItemCount() - 2);
				bMakeItem = true;
			}
		}
	}
	// Attack Up
	else if (Index == 14)
	{
		// 공격력이 30을 넘으면 더이상 아이템을 못만든다
		if (SurvivorState.fAttack < 30.f)
		{
			UInventoryItemData* Horn = Cast<UInventoryItemData>(List->GetItemAt(6));
			UInventoryItemData* AttackUp = Cast<UInventoryItemData>(List->GetItemAt(14));

			if (Horn->GetItemCount() >= 2)
			{
				AttackUp->SetItemCount(AttackUp->GetItemCount() + 1);
				Horn->SetItemCount(Horn->GetItemCount() - 2);
				bMakeItem = true;
			}
		}
	}

	// 전체 소리로 사운드 재생하는 함수
	if (bMakeItem)
		UGameplayStatics::PlaySound2D(this, MakingSound, 2.5f);
	else
		UGameplayStatics::PlaySound2D(this, UnMakingSound, 2.f);

	// List 업데이트
	List->RegenerateAllEntries();
}

void APlayerSurvivor::SetMoistureUp(bool MoistureUp)
{
	bMoistureUp = MoistureUp;
}

void APlayerSurvivor::EnableWeaponCollision(bool bEnable)
{
	if (bEnable)
	{
		WeaponBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	}
	else
	{
		WeaponBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
}

void APlayerSurvivor::SetBeginOverlapEnable(bool bBeginOverlap)
{
	bBeginOverlapEnable = bBeginOverlap;
}

// 화살 개수를 리턴하는 함수
int32 APlayerSurvivor::GetArrowNum()
{
	UInventoryItemData* Arrow = Cast<UInventoryItemData>(List->GetItemAt(7));

	return Arrow->GetItemCount();
}

// 화살 사용시 화살 개수를 감소시키는 함수
void APlayerSurvivor::ReduceArrowNum()
{
	UInventoryItemData* Arrow = Cast<UInventoryItemData>(List->GetItemAt(7));

	// 화살 개수 감소
	Arrow->SetItemCount(Arrow->GetItemCount() - 1); 

	// Arrow State 업데이트
	if (IsValid(ArrowState))
		ArrowState->SetArrowNum(Arrow->GetItemCount());

	// List 업데이트
	List->RegenerateAllEntries();
}

// 발사체 액터 생성 함수
void APlayerSurvivor::ArrowAttack()
{
	// 화살이 발사될 위치를 설정한다
	FVector vPos = GetActorLocation() + GetActorUpVector() * 50.f + GetActorForwardVector() * 100.f;

	// 화살 개수 감소 함수 호출
	ReduceArrowNum();

	// 스폰 파라미터를 설정한다
	FActorSpawnParameters params;
	params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	// 월드에 액터를 배치한다
	AProjectileArrow* ProjectileArrow = GetWorld()->SpawnActor<AProjectileArrow>(ProjectileArrowClass, vPos, GetActorRotation(), params);
}

void APlayerSurvivor::WeaponBeginOverlap(UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	// WeaponBeginOverlap이 계속 발동되어 설정해놓은 bool 변수
	if (bBeginOverlapEnable)
	{
		// 이 변수를 false로 초기화해주고 Attack이 끝나면 노티파이를 이용해 다시 true로 바꾼다
		bBeginOverlapEnable = false;
		
		FDamageEvent DamageEvent;

		UGameplayStatics::PlaySoundAtLocation(this, SwordSlashSound, GetActorLocation(), 0.5f);

		// 여기서 OtherActor는 플레이어와 충돌한 객체, 즉 몬스터 객체이다
		float fDamage = OtherActor->TakeDamage(SurvivorState.fAttack, DamageEvent, GetController(), this);
	}
}

void APlayerSurvivor::WeaponEndOverlap(UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{

}
