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

	void UpdateMeshFromDataAsset();
	void Initialize(UWWWandDataAsset* InWandData);
	
	UWWWandDataAsset* GetWandData();
	
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;

protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Data", Replicated)
	TObjectPtr<UWWWandDataAsset> WandData;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UStaticMeshComponent> Mesh;
};
