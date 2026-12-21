// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ActiveGameplayEffectHandle.h"
#include "GameplayAbilitySpecHandle.h"
#include "Components/ActorComponent.h"
#include "WWWandEquipmentComponent.generated.h"


class UWWWandDataAsset;
class AWWWand;
class UAbilitySystemComponent;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class WANDWARPROJECT_API UWWWandEquipmentComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UWWWandEquipmentComponent();
	
	void InitializeWithASC(UAbilitySystemComponent* ASC, USkeletalMeshComponent* PawnMesh);

	bool EquipWand(UWWWandDataAsset* WandData);
	void UnequipWand();
	
	AWWWand* GetEquippedWand();
protected:
	

	
private:
	TWeakObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
	
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USkeletalMeshComponent> PawnMesh;
	
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<AWWWand> EquippedWand;
	
	TArray<FGameplayAbilitySpecHandle> GrantedAbilityHandles;
	TArray<FActiveGameplayEffectHandle> AppliedEffectHandles;

};
