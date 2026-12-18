// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "AttributeSet.h"
#include "WWBaseAttributeSet.generated.h"

/**
 * Базовый набор атрибутов персонажа WandWar: здоровье, мана, выносливость.
 *
 * - Все атрибуты реплицируются всем клиентам (COND_None + REPNOTIFY_Always),
 *   чтобы полоски чужих игроков тоже были актуальны.
 * - Текущие значения клэмпятся в [0, Max*] и для Base, и для Current значения.
 * - Если Max* уменьшается ниже текущего значения, текущее опускается до нового максимума (только на сервере).
 *
 * Инициализация: значения из конструктора — запасные. Обычно их задаёт стартовый Instant GE.
 * В таком GE модификаторы Max* должны идти раньше модификаторов Health/Mana/Stamina,
 * иначе текущее значение обрежется по старому максимуму.
 */
UCLASS()
class WANDWARPROJECT_API UWWBaseAttributeSet : public UAttributeSet
{
	GENERATED_BODY()

public:

	UWWBaseAttributeSet();

	//~ Begin UObject Interface
	virtual void GetLifetimeReplicatedProps(TArray<class FLifetimeProperty>& OutLifetimeProps) const override;
	//~ End UObject Interface

	//~ Begin UAttributeSet Interface
	virtual void PreAttributeBaseChange(const FGameplayAttribute& Attribute, float& NewValue) const override;
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	virtual void PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue) override;
	//~ End UAttributeSet Interface

	// ===============================
	// ============Health=============
	// ===============================
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Health, Category = "Attributes|Health")
	FGameplayAttributeData Health;
	ATTRIBUTE_ACCESSORS_BASIC(UWWBaseAttributeSet, Health)

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxHealth, Category = "Attributes|Health")
	FGameplayAttributeData MaxHealth;
	ATTRIBUTE_ACCESSORS_BASIC(UWWBaseAttributeSet, MaxHealth)

	// ===============================
	// =============Mana==============
	// ===============================
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Mana, Category = "Attributes|Mana")
	FGameplayAttributeData Mana;
	ATTRIBUTE_ACCESSORS_BASIC(UWWBaseAttributeSet, Mana)

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxMana, Category = "Attributes|Mana")
	FGameplayAttributeData MaxMana;
	ATTRIBUTE_ACCESSORS_BASIC(UWWBaseAttributeSet, MaxMana)

	// ===============================
	// ============Stamina============
	// ===============================
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Stamina, Category = "Attributes|Stamina")
	FGameplayAttributeData Stamina;
	ATTRIBUTE_ACCESSORS_BASIC(UWWBaseAttributeSet, Stamina)

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxStamina, Category = "Attributes|Stamina")
	FGameplayAttributeData MaxStamina;
	ATTRIBUTE_ACCESSORS_BASIC(UWWBaseAttributeSet, MaxStamina)

protected:

	// ===============================
	// ===========RepNotify===========
	// ===============================
	UFUNCTION()
	virtual void OnRep_Health(const FGameplayAttributeData& OldHealth);
	UFUNCTION()
	virtual void OnRep_MaxHealth(const FGameplayAttributeData& OldMaxHealth);

	UFUNCTION()
	virtual void OnRep_Mana(const FGameplayAttributeData& OldMana);
	UFUNCTION()
	virtual void OnRep_MaxMana(const FGameplayAttributeData& OldMaxMana);

	UFUNCTION()
	virtual void OnRep_Stamina(const FGameplayAttributeData& OldStamina);
	UFUNCTION()
	virtual void OnRep_MaxStamina(const FGameplayAttributeData& OldMaxStamina);

private:

	/** Общий клэмп для PreAttributeBaseChange / PreAttributeChange. */
	void ClampAttribute(const FGameplayAttribute& Attribute, float& NewValue) const;

	/** Опускает текущее значение атрибута до нового максимума, если оно его превышает. Работает только на сервере. */
	void ClampCurrentToNewMax(const FGameplayAttribute& CurrentAttribute, float CurrentValue, float NewMaxValue) const;

};
