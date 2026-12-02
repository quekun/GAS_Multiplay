// practice

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"


#include "GM_AbilitySystemComponent.generated.h"


/**
 * 
 */
UCLASS()
class GAS_MULTIPLAY_API UGM_AbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()
	
public:
	/* On the Server */
	virtual void OnGiveAbility(FGameplayAbilitySpec& AbilitySpec) override;

	/* On the Client */
	virtual void OnRep_ActivateAbilities() override;

	UFUNCTION(BlueprintCallable, Category = "GM|GAS")
	void SetAbilityLevel(TSubclassOf<UGameplayAbility> Ability, int32 NewLevel);

	UFUNCTION(BlueprintCallable, Category = "GM|GAS")
	void AddAbilityLevel(TSubclassOf<UGameplayAbility> Ability, int32 AddLevel);
	
private:
	void HandleAutoActivateAbility(const FGameplayAbilitySpec& AbilitySpec);
};
