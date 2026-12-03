#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "BasePlayerAttributeSet.generated.h"

class ABHPlayerControllerBase;
class BHTags;

#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FBHOnDeath, AActor*, SourceActor, AActor*, TargetActor);


UCLASS()
class GAS_KT_API UBasePlayerAttributeSet : public UAttributeSet
{
	GENERATED_BODY()

public:
	UBasePlayerAttributeSet();

	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	virtual void PostAttributeChange(const FGameplayAttribute& Attribute, float OldValue, float NewValue) override;
	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	
	/** Broadcast on the server when Health reaches zero. */


	UPROPERTY(BlueprintAssignable, Category = "Death")
	FBHOnDeath OnDeath;

	UFUNCTION(BlueprintPure, Category = "Attributes")
	bool IsAlive() const;

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Health, Category = "Resources")
	FGameplayAttributeData Health;
	ATTRIBUTE_ACCESSORS(UBasePlayerAttributeSet, Health)

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxHealth, Category = "Resources")
	FGameplayAttributeData MaxHealth;
	ATTRIBUTE_ACCESSORS(UBasePlayerAttributeSet, MaxHealth)

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Mana, Category = "Resources")
	FGameplayAttributeData Mana;
	ATTRIBUTE_ACCESSORS(UBasePlayerAttributeSet, Mana)

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxMana, Category = "Resources")
	FGameplayAttributeData MaxMana;
	ATTRIBUTE_ACCESSORS(UBasePlayerAttributeSet, MaxMana)

	/** Meta attribute: damage gameplay effects write here; applied to Health in PostGameplayEffectExecute. Not replicated. */

	UPROPERTY(BlueprintReadOnly, Category = "Meta")
	FGameplayAttributeData Damage;
	ATTRIBUTE_ACCESSORS(UBasePlayerAttributeSet, Damage)



protected:
	UFUNCTION()
	void OnRep_Health(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_MaxHealth(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_Mana(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_MaxMana(const FGameplayAttributeData& OldValue);
};
