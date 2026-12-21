// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "MoverInputCmdContext.h"
#include "HeroInputComponent.generated.h"

class UInputAction;
class UInputMappingContext;
class UEnhancedInputComponent;
class UEnhancedInputLocalPlayerSubsystem;
class APlayerController;
struct FInputActionValue;

/**
 * Ввод игрока для pawn на Mover.
 *
 * - Самостоятельный: при появлении локального PlayerController сам добавляет свой IMC
 *   и кладёт свой InputComponent в стек ввода контроллера; при уходе контроллера и в EndPlay снимает их.
 * - Обработчики кнопок только запоминают намерения; Mover забирает их в ProduceInput на тике симуляции.
 * - Mover находит этот компонент сам (в своём BeginPlay). Pawn НЕ должен реализовывать IMoverInputProducerInterface.
 */
UCLASS(ClassGroup = (Input), meta = (BlueprintSpawnableComponent))
class WANDWARPROJECT_API UHeroInputComponent : public UActorComponent, public IMoverInputProducerInterface
{
	GENERATED_BODY()

public:
	UHeroInputComponent();

	bool IsInputActive() const { return bInputActive; }
	const UInputMappingContext* GetMappingContext() const { return defaultMappingContext; }

	// UActorComponent
	virtual void InitializeComponent() override;
	virtual void UninitializeComponent() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	// IMoverInputProducerInterface (BlueprintNativeEvent -> переопределяем _Implementation)
	virtual void ProduceInput_Implementation(int32 SimTimeMs, FMoverInputCmdContext& InputCmdResult) override;

protected:
	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly, Category = "Input")
	TObjectPtr<UInputMappingContext> defaultMappingContext;

	UPROPERTY(EditDefaultsOnly, Category = "Input")
	int32 MappingPriority = 0;

	UPROPERTY(EditDefaultsOnly, Category = "Input|Actions")
	TObjectPtr<UInputAction> MoveForwardAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input|Actions")
	TObjectPtr<UInputAction> MoveRightAction;

	/** Необязательно: Axis2D, X — yaw, Y — pitch. */
	UPROPERTY(EditDefaultsOnly, Category = "Input|Actions")
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY(EditDefaultsOnly, Category = "Input|Actions")
	TObjectPtr<UInputAction> JumpAction;

	/** true — поворачиваться по направлению движения, false — смотреть туда же, куда камера. */
	UPROPERTY(EditDefaultsOnly, Category = "Input|Movement")
	bool bOrientToMovement = false;

private:
	UFUNCTION()
	void OnOwnerControllerChanged(APawn* Pawn, AController* OldController, AController* NewController);

	void SetupInput(APlayerController* PC);
	void TeardownInput();
	bool IsMappingContextUsedByCurrentPawn() const;
	void ResetIntents();

	void OnMoveForward(const FInputActionValue& Value);
	void OnMoveForwardCompleted(const FInputActionValue& Value);
	void OnMoveRight(const FInputActionValue& Value);
	void OnMoveRightCompleted(const FInputActionValue& Value);
	void OnLook(const FInputActionValue& Value);
	void OnJumpStarted(const FInputActionValue& Value);
	void OnJumpCompleted(const FInputActionValue& Value);

	UPROPERTY(Transient)
	TObjectPtr<UEnhancedInputComponent> BoundInputComponent;

	// Слабые ссылки: при снятии контроллер у pawn может быть уже пустым или уничтоженным.
	TWeakObjectPtr<APlayerController> BoundController;
	TWeakObjectPtr<UEnhancedInputLocalPlayerSubsystem> BoundSubsystem;

	bool bInputActive = false;

	// Намерения, которые забирает Mover. X — вправо/влево, Y — вперёд/назад.
	FVector2D CachedMoveInput = FVector2D::ZeroVector;
	bool bJumpHeld = false;
	bool bJumpJustPressed = false; // защёлка, сбрасывается в ProduceInput
};
