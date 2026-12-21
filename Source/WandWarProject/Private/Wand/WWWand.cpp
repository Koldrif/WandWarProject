// Fill out your copyright notice in the Description page of Project Settings.


#include "Wand/WWWand.h"

#include "Net/UnrealNetwork.h"
#include "Wand/WWWandDataAsset.h"


// Sets default values
AWWWand::AWWWand()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;
	bNetUseOwnerRelevancy = true;
	
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
	SetRootComponent(Mesh);
	
	Mesh->SetSimulatePhysics(false);
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Mesh->SetIsReplicated(true);
}

void AWWWand::UpdateMeshFromDataAsset()
{
	if (!HasAuthority() || !IsValid(WandData))
		return;
	
	if (auto newMesh = WandData.Get()->Mesh)
	{
		Mesh->SetStaticMesh(newMesh);
	}
}

void AWWWand::Initialize(UWWWandDataAsset* InWandData)
{
	if (!HasAuthority() || !IsValid(InWandData))
		return;
	WandData = InWandData;
	
	UpdateMeshFromDataAsset();
}

UWWWandDataAsset* AWWWand::GetWandData()
{
	return WandData;
}

void AWWWand::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	
	DOREPLIFETIME(ThisClass, WandData);
}


