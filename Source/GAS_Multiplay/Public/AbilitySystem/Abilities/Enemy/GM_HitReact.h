// practice

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/GM_GameplayAbility.h"
#include "GM_HitReact.generated.h"

/**
 * 
 */
UCLASS()
class GAS_MULTIPLAY_API UGM_HitReact : public UGM_GameplayAbility
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable)
	void CacheHitDirectionVectors(AActor* Instigator);

	UPROPERTY(BlueprintReadOnly)
	FVector AvatarForward;

	UPROPERTY(BlueprintReadOnly)
	FVector ToInstigator;


};
