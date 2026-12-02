// practice

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "GM_GameplayAbility.generated.h"

/**
 * 
 */
UCLASS()
class GAS_MULTIPLAY_API UGM_GameplayAbility : public UGameplayAbility
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	bool bDebug{ true };

	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, 
		const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo,
		const FGameplayEventData* TriggerEventData) override;
};
