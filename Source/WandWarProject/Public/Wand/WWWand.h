// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WWWand.generated.h"

class UWWWandDataAsset;

UCLASS()
class WANDWARPROJECT_API AWWWand : public AActor
{
	GENERATED_BODY()

public:
	AWWWand();
	
	void Initialize(UWWWandDataAsset* InWandData);
	
	UWWWandDataAsset* GetWandData();

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Data")
	TObjectPtr<UWWWandDataAsset> WandData;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	UStaticMeshComponent* Mesh;
};
