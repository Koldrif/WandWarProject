// Fill out your copyright notice in the Description page of Project Settings.


#include "Wand/WWWandEquipmentComponent.h"
#include "AbilitySystemComponent.h"
#include "Net/UnrealNetwork.h"
#include "Wand/WWWand.h"
#include "Wand/WWWandDataAsset.h"


UWWWandEquipmentComponent::UWWWandEquipmentComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	SetIsReplicatedByDefault(true);
	
}

void UWWWandEquipmentComponent::InitializeWithASC(UAbilitySystemComponent* ASC, USkeletalMeshComponent* InPawnMesh)
{
	AbilitySystemComponent = ASC;
	PawnMesh = InPawnMesh;
}

bool UWWWandEquipmentComponent::EquipWand(UWWWandDataAsset* WandData)
{
	if (!GetOwner()->HasAuthority())
	{
		return false;
	}
	
	if (!IsValid(WandData) || !GetWorld() || !IsValid(PawnMesh) || !GetOwner()->HasAuthority())
		return false;
	
	const FTransform SpawnTransform = PawnMesh->GetSocketTransform(GripSocketName, RTS_World);

	auto Wand = WandData->SpawnWand(this, SpawnTransform);

	if (!IsValid(Wand))
		return false;

	Wand->SetOwner(GetOwner());
	Wand->SetInstigator(Cast<APawn>(GetOwner()));
	Wand->SetActorEnableCollision(false);

	const bool bAttached = Wand->AttachToComponent(PawnMesh, FAttachmentTransformRules::SnapToTargetIncludingScale,
	                                               GripSocketName);
	
	if (!bAttached)
	{
		Wand->Destroy();
		return false;
	}
	
	UnequipWand();
	EquippedWand = Wand;
	
	return true;
}

void UWWWandEquipmentComponent::UnequipWand()
{
	if (!GetOwner()->HasAuthority() || !IsValid(EquippedWand))
	{
		return;
	}
	EquippedWand->Destroy();
	EquippedWand = nullptr;
}

AWWWand* UWWWandEquipmentComponent::GetEquippedWand()
{
	return EquippedWand;
}

void UWWWandEquipmentComponent::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(ThisClass, EquippedWand);
}
