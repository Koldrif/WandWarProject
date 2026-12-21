// Fill out your copyright notice in the Description page of Project Settings.

#include "Components/Input/WWHeroInputComponent.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "InputMappingContext.h"
#include "Engine/Engine.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Character.h"

UWWHeroInputComponent::UWWHeroInputComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	bWantsInitializeComponent = true; // без этого InitializeComponent не вызовется
	SetIsReplicatedByDefault(false);  // ввод только локальный
}

void UWWHeroInputComponent::InitializeComponent()
{
	Super::InitializeComponent();

	ACharacter* Character = GetOwner<ACharacter>();
	if (!ensureMsgf(Character, TEXT("UWWHeroInputComponent must be attached to an ACharacter (%s)"), *GetNameSafe(GetOwner())))
	{
		return;
	}

	if (UCharacterMovementComponent* Movement = Character->GetCharacterMovement())
	{
		Character->bUseControllerRotationYaw = !bOrientToMovement;
		Movement->bOrientRotationToMovement = bOrientToMovement;
		Movement->bUseControllerDesiredRotation = false;
	}

	// Срабатывает и на сервере (Possess/UnPossess), и на клиенте (OnRep_Controller).
	Character->ReceiveControllerChangedDelegate.AddUniqueDynamic(this, &ThisClass::OnOwnerControllerChanged);

	// На случай, если компонент добавили, когда pawn уже управляется.
	OnOwnerControllerChanged(Character, nullptr, Character->GetController());
}

void UWWHeroInputComponent::UninitializeComponent()
{
	if (APawn* OwnerPawn = GetOwner<APawn>())
	{
		OwnerPawn->ReceiveControllerChangedDelegate.RemoveDynamic(this, &ThisClass::OnOwnerControllerChanged);
	}

	TeardownInput();
	Super::UninitializeComponent();
}

void UWWHeroInputComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	TeardownInput(); // pawn уничтожили, пока им управляли
	Super::EndPlay(EndPlayReason);
}

void UWWHeroInputComponent::OnOwnerControllerChanged(APawn* Pawn, AController* OldController, AController* NewController)
{
	APlayerController* NewPC = Cast<APlayerController>(NewController);
	const bool bNewIsLocalPlayer = NewPC && NewPC->IsLocalController();

	// Ушёл контроллер, под который мы настраивались.
	if (bInputActive && BoundController.Get() != NewPC)
	{
		TeardownInput();
	}

	// Пришёл локальный игрок. Боты и чужие игроки на сервере сюда не попадают.
	if (bNewIsLocalPlayer && !bInputActive)
	{
		SetupInput(NewPC);
	}
}

void UWWHeroInputComponent::SetupInput(APlayerController* PC)
{
	ULocalPlayer* LocalPlayer = PC->GetLocalPlayer();
	UEnhancedInputLocalPlayerSubsystem* Subsystem =
		LocalPlayer ? LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>() : nullptr;
	if (!Subsystem)
	{
		return;
	}

	// 1. Mapping context.
	if (defaultMappingContext)
	{
		Subsystem->AddMappingContext(defaultMappingContext, MappingPriority);
	}

	// 2. Свой InputComponent с привязками — в стек ввода контроллера.
	BoundInputComponent = NewObject<UEnhancedInputComponent>(GetOwner()); // имя сгенерируется уникальное
	BoundInputComponent->RegisterComponent();

	if (MoveForwardAction)
	{
		BoundInputComponent->BindAction(MoveForwardAction, ETriggerEvent::Triggered, this, &ThisClass::OnMoveForward);
	}
	if (MoveRightAction)
	{
		BoundInputComponent->BindAction(MoveRightAction, ETriggerEvent::Triggered, this, &ThisClass::OnMoveRight);
	}
	if (LookAction)
	{
		BoundInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ThisClass::OnLook);
	}
	if (JumpAction)
	{
		BoundInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ThisClass::OnJumpStarted);
		BoundInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ThisClass::OnJumpCompleted);
		BoundInputComponent->BindAction(JumpAction, ETriggerEvent::Canceled, this, &ThisClass::OnJumpCompleted);
	}

	PC->PushInputComponent(BoundInputComponent);

	BoundController = PC;
	BoundSubsystem = Subsystem;
	bInputActive = true;

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(INDEX_NONE, 5.f, FColor::Yellow,
			FString::Printf(TEXT("Hero input was set up for: %s"), *LocalPlayer->GetName()));
	}
}

void UWWHeroInputComponent::TeardownInput()
{
	if (!bInputActive)
	{
		return;
	}

	if (BoundInputComponent)
	{
		if (APlayerController* PC = BoundController.Get())
		{
			PC->PopInputComponent(BoundInputComponent);
		}
		BoundInputComponent->DestroyComponent();
		BoundInputComponent = nullptr;
	}

	// Снимаем IMC, если только новый pawn этого игрока не использует тот же самый (ловушка с респауном).
	if (UEnhancedInputLocalPlayerSubsystem* Subsystem = BoundSubsystem.Get())
	{
		if (defaultMappingContext && !IsMappingContextUsedByCurrentPawn())
		{
			Subsystem->RemoveMappingContext(defaultMappingContext);
		}
	}

	BoundController.Reset();
	BoundSubsystem.Reset();
	if (ACharacter* Character = GetOwner<ACharacter>())
	{
		Character->StopJumping();
	}
	bInputActive = false;
}

bool UWWHeroInputComponent::IsMappingContextUsedByCurrentPawn() const
{
	const APlayerController* PC = BoundController.Get();
	const APawn* CurrentPawn = PC ? PC->GetPawn() : nullptr;
	if (!CurrentPawn || CurrentPawn == GetOwner())
	{
		return false;
	}

	const UWWHeroInputComponent* Other = CurrentPawn->FindComponentByClass<UWWHeroInputComponent>();
	return Other && Other->IsInputActive() && Other->GetMappingContext() == defaultMappingContext;
}

void UWWHeroInputComponent::OnMoveForward(const FInputActionValue& Value)
{
	if (ACharacter* Character = GetOwner<ACharacter>())
	{
		const FRotator YawRotation(0.f, Character->GetControlRotation().Yaw, 0.f);
		Character->AddMovementInput(YawRotation.Vector(), Value.Get<float>());
	}
}

void UWWHeroInputComponent::OnMoveRight(const FInputActionValue& Value)
{
	if (ACharacter* Character = GetOwner<ACharacter>())
	{
		const FRotator YawRotation(0.f, Character->GetControlRotation().Yaw, 0.f);
		Character->AddMovementInput(YawRotation.RotateVector(FVector::RightVector), Value.Get<float>());
	}
}

void UWWHeroInputComponent::OnLook(const FInputActionValue& Value)
{
	if (APawn* OwnerPawn = GetOwner<APawn>())
	{
		const FVector2D Look = Value.Get<FVector2D>();
		OwnerPawn->AddControllerYawInput(Look.X);
		OwnerPawn->AddControllerPitchInput(Look.Y);
	}
}

void UWWHeroInputComponent::OnJumpStarted(const FInputActionValue& Value)
{
	if (ACharacter* Character = GetOwner<ACharacter>())
	{
		Character->Jump();
	}
}

void UWWHeroInputComponent::OnJumpCompleted(const FInputActionValue& Value)
{
	if (ACharacter* Character = GetOwner<ACharacter>())
	{
		Character->StopJumping();
	}
}
