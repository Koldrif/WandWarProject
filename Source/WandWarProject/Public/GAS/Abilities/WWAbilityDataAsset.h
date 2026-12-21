// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "Engine/DataAsset.h"
#include "WWAbilityDataAsset.generated.h"

/**
 * 
 */
UCLASS()
class WANDWARPROJECT_API UWWAbilityDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Ability")
	FText DisplayName;

	// Логика применения способности.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Ability")
	TSubclassOf<UGameplayAbility> AbilityClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Balance",
		meta=(ClampMin="0.0"))
	float Damage = 10.f;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Balance",
		meta=(ClampMin="0.0"))
	float ManaCost = 5.f;

	// В секундах.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Balance",
		meta=(ClampMin="0.0", Units="s"))
	float Cooldown = 1.f;

	// Используется способностями, запускающими снаряд.
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Projectile")
	TSubclassOf<AActor> ProjectileClass;
};
