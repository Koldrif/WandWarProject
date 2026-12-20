// Fill out your copyright notice in the Description page of Project Settings.


#include "Player/WWPlayerState.h"

#include "AbilitySystemComponent.h"
#include "GAS/Attributes/WWBaseAttributeSet.h"

AWWPlayerState::AWWPlayerState()
{
	AbilitySystemComponent = CreateDefaultSubobject<UAbilitySystemComponent>("Ability System Component");
	
	AbilitySystemComponent->SetIsReplicated(true);
	
	Attributes = CreateDefaultSubobject<UWWBaseAttributeSet>("Attributes");
}

UAbilitySystemComponent* AWWPlayerState::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent.Get();
}
