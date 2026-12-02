// practice

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GM_Projectile.generated.h"

class UGameplayEffect;
class UProjectileMovementComponent;

UCLASS()
class GAS_MULTIPLAY_API AGM_Projectile : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AGM_Projectile();

	virtual void NotifyActorBeginOverlap(AActor* OtherActor) override;
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly,meta=(ExposeOnSpawn,ClampMin="0.0"))
	float Damage{-25.f};
	
	UFUNCTION(BlueprintImplementableEvent)
	void SpawnEffects();
private:
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UProjectileMovementComponent> ProjectileMovement;
	
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<UGameplayEffect> DamageEffect;
};
