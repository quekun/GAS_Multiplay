// practice

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/GM_GameplayAbility.h"
#include "GM_Primary.generated.h"

/**
 * 
 */
UCLASS()
class GAS_MULTIPLAY_API UGM_Primary : public UGM_GameplayAbility
{
	GENERATED_BODY()
	
public:
	

	UFUNCTION(BlueprintCallable, Category = "GM|GAS")
	void SendEventToActor(const TArray<AActor*>& HitActors);

protected:
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly, Category = "GM|GAS")
	float Radius{ 100.f };

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GM|GAS")
	float HitBoxForwardOffset{ 200.f };
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "GM|GAS")
	float HitBoxElevationOffset{ 20.f };
};
