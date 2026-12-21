// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "WWHeroInputComponent.generated.h"

class UInputAction;
class UInputMappingContext;
class UEnhancedInputComponent;
class UEnhancedInputLocalPlayerSubsystem;
class APlayerController;
struct FInputActionValue;

/** Локальный ввод для ACharacter. Привязки следуют за контроллером игрока. */
UCLASS(Blueprintable, ClassGroup = (Input), meta = (BlueprintSpawnableComponent))
class WANDWARPROJECT_API UWWHeroInputComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UWWHeroInputComponent();

	bool IsInputActive() const { return bInputActive; }
	const UInputMappingContext* GetMappingContext() const { return defaultMappingContext; }

	// UActorComponent
	virtual void InitializeComponent() override;
	virtual void UninitializeComponent() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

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

	void OnMoveForward(const FInputActionValue& Value);
	void OnMoveRight(const FInputActionValue& Value);
	void OnLook(const FInputActionValue& Value);
	void OnJumpStarted(const FInputActionValue& Value);
	void OnJumpCompleted(const FInputActionValue& Value);

	UPROPERTY(Transient)
	TObjectPtr<UEnhancedInputComponent> BoundInputComponent;

	// Слабые ссылки: при снятии контроллер у pawn может быть уже пустым или уничтоженным.
	TWeakObjectPtr<APlayerController> BoundController;
	TWeakObjectPtr<UEnhancedInputLocalPlayerSubsystem> BoundSubsystem;

	bool bInputActive = false;
};
