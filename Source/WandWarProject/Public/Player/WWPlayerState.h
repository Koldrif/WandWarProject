// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemInterface.h"
#include "GameFramework/PlayerState.h"
#include "WWPlayerState.generated.h"

class UWWBaseAttributeSet;
/**
 * 
 */
UCLASS()
class WANDWARPROJECT_API AWWPlayerState : public APlayerState, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	AWWPlayerState();
	
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	
private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="GAS", meta=(AllowPrivateAccess=true))
	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="GAS", meta=(AllowPrivateAccess=true))
	TObjectPtr<UWWBaseAttributeSet> Attributes;
};
