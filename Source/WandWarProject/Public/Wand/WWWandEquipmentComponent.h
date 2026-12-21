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
	
	UFUNCTION(BlueprintCallable)
	void InitializeWithASC(UAbilitySystemComponent* ASC, USkeletalMeshComponent* PawnMesh);

	UFUNCTION(BlueprintCallable)
	bool EquipWand(UWWWandDataAsset* WandData);
	
	UFUNCTION(BlueprintCallable)
	void UnequipWand();
	
	UFUNCTION(BlueprintCallable)
	AWWWand* GetEquippedWand();
	
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	
protected:
	
	UPROPERTY(EditDefaultsOnly, Category="Equipment")
	FName GripSocketName = "HandGrip_R";
	
private:
	
	TWeakObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
	
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USkeletalMeshComponent> PawnMesh;
	
	UPROPERTY(VisibleAnywhere, Replicated)
	TObjectPtr<AWWWand> EquippedWand;
	
	TArray<FGameplayAbilitySpecHandle> GrantedAbilityHandles;
	TArray<FActiveGameplayEffectHandle> AppliedEffectHandles;

};
