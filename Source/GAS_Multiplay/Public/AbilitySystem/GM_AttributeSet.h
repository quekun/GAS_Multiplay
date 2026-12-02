// practice

#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystem/GM_AbilitySystemComponent.h"
#include "GM_AttributeSet.generated.h"


#define ATTRIBUTE_ACCESSOR(ClassName,PropertyName) \
	GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName,PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
	GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FAttributesInitialisedSignature);

/**
 * 
 */
UCLASS()
class GAS_MULTIPLAY_API UGM_AttributeSet : public UAttributeSet
{
	GENERATED_BODY()
	
public:
	FAttributesInitialisedSignature OnAttributesInitialisedDelegate;

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing=OnRep_Health)
	FGameplayAttributeData Health;

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxHealth)
	FGameplayAttributeData MaxHealth;

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Mana)
	FGameplayAttributeData Mana;

	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxMana)
	FGameplayAttributeData MaxMana;

	ATTRIBUTE_ACCESSOR(ThisClass, Health)
	ATTRIBUTE_ACCESSOR(ThisClass, MaxHealth)
	ATTRIBUTE_ACCESSOR(ThisClass, Mana)
	ATTRIBUTE_ACCESSOR(ThisClass, MaxMana)

	UPROPERTY(ReplicatedUsing = OnRep_AttributesInitialised)
	bool bAttributesInitialised{ false };

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;

	UFUNCTION()
	void OnRep_Health(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_MaxHealth(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_Mana(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_MaxMana(const FGameplayAttributeData& OldValue);

	UFUNCTION()
	void OnRep_AttributesInitialised();
};
