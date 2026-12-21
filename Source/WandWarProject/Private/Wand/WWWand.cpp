// Fill out your copyright notice in the Description page of Project Settings.


#include "Wand/WWWand.h"

#include "Wand/WWWandDataAsset.h"


// Sets default values
AWWWand::AWWWand()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>("Mesh");
	SetRootComponent(Mesh);
	
	Mesh->SetSimulatePhysics(false);
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void AWWWand::Initialize(UWWWandDataAsset* InWandData)
{
	WandData = InWandData;
	
	Mesh->SetStaticMesh(WandData.Get()->Mesh);
}

UWWWandDataAsset* AWWWand::GetWandData()
{
	return WandData;
}

