// Fill out your copyright notice in the Description page of Project Settings.

#include "Components/Input/HeroInputComponent.h"

#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "InputMappingContext.h"
#include "Engine/Engine.h"
#include "Engine/LocalPlayer.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "MoverDataModelTypes.h"

UHeroInputComponent::UHeroInputComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	bWantsInitializeComponent = true; // без этого InitializeComponent не вызовется
	SetIsReplicatedByDefault(false);  // ввод только локальный
}

void UHeroInputComponent::InitializeComponent()
{
	Super::InitializeComponent();

	APawn* OwnerPawn = GetOwner<APawn>();
	if (!ensureMsgf(OwnerPawn, TEXT("UHeroInputComponent must be attached to a Pawn (%s)"), *GetNameSafe(GetOwner())))
	{
		return;
	}

	// Срабатывает и на сервере (Possess/UnPossess), и на клиенте (OnRep_Controller).
	OwnerPawn->ReceiveControllerChangedDelegate.AddUniqueDynamic(this, &ThisClass::OnOwnerControllerChanged);

	// На случай, если компонент добавили, когда pawn уже управляется.
	OnOwnerControllerChanged(OwnerPawn, nullptr, OwnerPawn->GetController());
}

void UHeroInputComponent::UninitializeComponent()
{
	if (APawn* OwnerPawn = GetOwner<APawn>())
	{
		OwnerPawn->ReceiveControllerChangedDelegate.RemoveDynamic(this, &ThisClass::OnOwnerControllerChanged);
	}

	Super::UninitializeComponent();
}

void UHeroInputComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	TeardownInput(); // pawn уничтожили, пока им управляли
	Super::EndPlay(EndPlayReason);
}

void UHeroInputComponent::OnOwnerControllerChanged(APawn* Pawn, AController* OldController, AController* NewController)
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

void UHeroInputComponent::SetupInput(APlayerController* PC)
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
		BoundInputComponent->BindAction(MoveForwardAction, ETriggerEvent::Completed, this, &ThisClass::OnMoveForwardCompleted);
	}
	if (MoveRightAction)
	{
		BoundInputComponent->BindAction(MoveRightAction, ETriggerEvent::Triggered, this, &ThisClass::OnMoveRight);
		BoundInputComponent->BindAction(MoveRightAction, ETriggerEvent::Completed, this, &ThisClass::OnMoveRightCompleted);
	}
	if (LookAction)
	{
		BoundInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ThisClass::OnLook);
	}
	if (JumpAction)
	{
		BoundInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ThisClass::OnJumpStarted);
		BoundInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ThisClass::OnJumpCompleted);
	}

	PC->PushInputComponent(BoundInputComponent);

	BoundController = PC;
	BoundSubsystem = Subsystem;
	ResetIntents();
	bInputActive = true;

	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(INDEX_NONE, 5.f, FColor::Yellow,
			FString::Printf(TEXT("Hero input was set up for: %s"), *LocalPlayer->GetName()));
	}
}

void UHeroInputComponent::TeardownInput()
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
	ResetIntents(); // иначе зажатая W продолжит «идти» в Mover
	bInputActive = false;
}

bool UHeroInputComponent::IsMappingContextUsedByCurrentPawn() const
{
	const APlayerController* PC = BoundController.Get();
	const APawn* CurrentPawn = PC ? PC->GetPawn() : nullptr;
	if (!CurrentPawn || CurrentPawn == GetOwner())
	{
		return false;
	}

	const UHeroInputComponent* Other = CurrentPawn->FindComponentByClass<UHeroInputComponent>();
	return Other && Other->IsInputActive() && Other->GetMappingContext() == defaultMappingContext;
}

void UHeroInputComponent::ResetIntents()
{
	CachedMoveInput = FVector2D::ZeroVector;
	bJumpHeld = false;
	bJumpJustPressed = false;
}

// ---------- Обработчики ввода: только запоминают намерения ----------

void UHeroInputComponent::OnMoveForward(const FInputActionValue& Value)
{
	CachedMoveInput.Y = Value.Get<float>(); // берёт X-компоненту: работает и для Axis1D, и для Axis2D
}

void UHeroInputComponent::OnMoveForwardCompleted(const FInputActionValue& Value)
{
	CachedMoveInput.Y = 0.f;
}

void UHeroInputComponent::OnMoveRight(const FInputActionValue& Value)
{
	CachedMoveInput.X = Value.Get<float>();
}

void UHeroInputComponent::OnMoveRightCompleted(const FInputActionValue& Value)
{
	CachedMoveInput.X = 0.f;
}

void UHeroInputComponent::OnLook(const FInputActionValue& Value)
{
	// Взгляд — это поворот контроллера; в Mover он попадёт как ControlRotation.
	if (APawn* OwnerPawn = GetOwner<APawn>())
	{
		const FVector2D Look = Value.Get<FVector2D>();
		OwnerPawn->AddControllerYawInput(Look.X);
		OwnerPawn->AddControllerPitchInput(Look.Y);
	}
}

void UHeroInputComponent::OnJumpStarted(const FInputActionValue& Value)
{
	bJumpHeld = true;
	bJumpJustPressed = true;
}

void UHeroInputComponent::OnJumpCompleted(const FInputActionValue& Value)
{
	bJumpHeld = false;
}

// ---------- Mover забирает намерения на тике симуляции ----------

void UHeroInputComponent::ProduceInput_Implementation(int32 SimTimeMs, FMoverInputCmdContext& InputCmdResult)
{
	FCharacterDefaultInputs& Inputs = InputCmdResult.InputCollection.FindOrAddMutableDataByType<FCharacterDefaultInputs>();

	const APawn* OwnerPawn = GetOwner<APawn>();
	if (!bInputActive || !OwnerPawn)
	{
		Inputs.SetMoveInput(EMoveInputType::None, FVector::ZeroVector);
		return;
	}

	const FRotator ControlRotation = OwnerPawn->GetControlRotation();
	const FRotator YawRotation(0.f, ControlRotation.Yaw, 0.f); // только yaw: взгляд вниз не замедляет
	const FVector Forward = YawRotation.RotateVector(FVector::ForwardVector);
	const FVector Right = YawRotation.RotateVector(FVector::RightVector);

	const FVector MoveIntent =
		(Forward * CachedMoveInput.Y + Right * CachedMoveInput.X).GetClampedToMaxSize(1.f);

	Inputs.SetMoveInput(EMoveInputType::DirectionalIntent, MoveIntent);
	Inputs.ControlRotation = ControlRotation;
	Inputs.OrientationIntent = bOrientToMovement ? MoveIntent.GetSafeNormal() : Forward;
	Inputs.bIsJumpPressed = bJumpHeld;
	Inputs.bIsJumpJustPressed = bJumpJustPressed; // CharacterMoverComponent сам прыгнет по этому флагу

	// Защёлку отдали Mover — сбрасываем, чтобы прыжок не сработал дважды.
	bJumpJustPressed = false;
}
