// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "Engine/DataAsset.h"
#include "GAS/Abilities/WWAbilityDataAsset.h"
#include "WWWandDataAsset.generated.h"


class AWWWand;
/**
 * 
 */
UCLASS()
class WANDWARPROJECT_API UWWWandDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, meta=(WorldContext="WorldContextObject"))
	AWWWand* SpawnWand(UObject* WorldContextObject, const FTransform& SpawnTransform);
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Wand")
	FText DisplayName;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Visual")
	TObjectPtr<UStaticMesh> Mesh;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Visual")
	TObjectPtr<UTexture2D> Icon;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="GAS")
	TArray<TObjectPtr<UWWAbilityDataAsset>> Abilities;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="GAS")
	TArray<TSubclassOf<UGameplayEffect>> Effect;
	
};
