// Fill out your copyright notice in the Description page of Project Settings.


#include "GAS/Attributes/WWBaseAttributeSet.h"

#include "Net/UnrealNetwork.h"

UWWBaseAttributeSet::UWWBaseAttributeSet()
{
	// Запасные значения; реальные задаёт стартовый GE.
	InitMaxHealth(100.f);
	InitHealth(100.f);

	InitMaxMana(100.f);
	InitMana(100.f);

	InitMaxStamina(100.f);
	InitStamina(100.f);
}

void UWWBaseAttributeSet::GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, Health, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, MaxHealth, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, Mana, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, MaxMana, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, Stamina, COND_None, REPNOTIFY_Always);
	DOREPLIFETIME_CONDITION_NOTIFY(ThisClass, MaxStamina, COND_None, REPNOTIFY_Always);
}

// ===============================
// =======Attribute changes=======
// ===============================

void UWWBaseAttributeSet::PreAttributeBaseChange(const FGameplayAttribute& Attribute, float& NewValue) const
{
	Super::PreAttributeBaseChange(Attribute, NewValue);

	ClampAttribute(Attribute, NewValue);
}

void UWWBaseAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);

	ClampAttribute(Attribute, NewValue);
}

void UWWBaseAttributeSet::PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue)
{
	Super::PostAttributeChange(Attribute, OldValue, NewValue);

	if (Attribute == GetMaxHealthAttribute())
	{
		ClampCurrentToNewMax(GetHealthAttribute(), GetHealth(), NewValue);
	}
	else if (Attribute == GetMaxManaAttribute())
	{
		ClampCurrentToNewMax(GetManaAttribute(), GetMana(), NewValue);
	}
	else if (Attribute == GetMaxStaminaAttribute())
	{
		ClampCurrentToNewMax(GetStaminaAttribute(), GetStamina(), NewValue);
	}
}

void UWWBaseAttributeSet::ClampAttribute(const FGameplayAttribute& Attribute, float& NewValue) const
{
	if (Attribute == GetHealthAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, GetMaxHealth());
	}
	else if (Attribute == GetMaxHealthAttribute())
	{
		// Максимум здоровья не может быть нулевым, иначе персонаж мёртв без урона.
		NewValue = FMath::Max(NewValue, 1.f);
	}
	else if (Attribute == GetManaAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, GetMaxMana());
	}
	else if (Attribute == GetMaxManaAttribute())
	{
		NewValue = FMath::Max(NewValue, 0.f);
	}
	else if (Attribute == GetStaminaAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, GetMaxStamina());
	}
	else if (Attribute == GetMaxStaminaAttribute())
	{
		NewValue = FMath::Max(NewValue, 0.f);
	}
}

void UWWBaseAttributeSet::ClampCurrentToNewMax(const FGameplayAttribute& CurrentAttribute, float CurrentValue, float NewMaxValue) const
{
	if (CurrentValue <= NewMaxValue)
	{
		return;
	}

	if (UAbilitySystemComponent* ASC = GetOwningAbilitySystemComponent())
	{
		// ApplyModToAttribute срабатывает только на авторитете; клиенты получат значение через репликацию.
		ASC->ApplyModToAttribute(CurrentAttribute, EGameplayModOp::Override, NewMaxValue);
	}
}

// ===============================
// ===========RepNotify===========
// ===============================

void UWWBaseAttributeSet::OnRep_Health(const FGameplayAttributeData& OldHealth)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UWWBaseAttributeSet, Health, OldHealth);
}

void UWWBaseAttributeSet::OnRep_MaxHealth(const FGameplayAttributeData& OldMaxHealth)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UWWBaseAttributeSet, MaxHealth, OldMaxHealth);
}

void UWWBaseAttributeSet::OnRep_Mana(const FGameplayAttributeData& OldMana)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UWWBaseAttributeSet, Mana, OldMana);
}

void UWWBaseAttributeSet::OnRep_MaxMana(const FGameplayAttributeData& OldMaxMana)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UWWBaseAttributeSet, MaxMana, OldMaxMana);
}

void UWWBaseAttributeSet::OnRep_Stamina(const FGameplayAttributeData& OldStamina)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UWWBaseAttributeSet, Stamina, OldStamina);
}

void UWWBaseAttributeSet::OnRep_MaxStamina(const FGameplayAttributeData& OldMaxStamina)
{
	GAMEPLAYATTRIBUTE_REPNOTIFY(UWWBaseAttributeSet, MaxStamina, OldMaxStamina);
}
