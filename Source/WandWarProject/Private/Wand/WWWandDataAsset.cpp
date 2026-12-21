// Fill out your copyright notice in the Description page of Project Settings.


#include "Wand/WWWandDataAsset.h"

#include "Wand/WWWand.h"

AWWWand* UWWWandDataAsset::SpawnWand(UObject* WorldContextObject, const FTransform& SpawnTransform)
{
	if (!IsValid(WorldContextObject))
		return nullptr;
	
	UWorld* World = WorldContextObject->GetWorld();
	if (!IsValid(World))
		return nullptr;
	
	AWWWand* Wand = World->SpawnActorDeferred<AWWWand>(AWWWand::StaticClass(), SpawnTransform);
	
	if (!Wand)
		return nullptr;
	
	Wand->Initialize(this);
	Wand->FinishSpawning(SpawnTransform);
	
	return Wand;
}
