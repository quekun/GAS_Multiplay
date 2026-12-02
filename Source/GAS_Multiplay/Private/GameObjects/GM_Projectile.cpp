// practice


#include "GameObjects/GM_Projectile.h"

#include "AbilitySystemComponent.h"
#include "GameplayEffectTypes.h"
#include "Character/PlayerCharacter.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "GameplayTags/GMTags.h"
#include "Utils/GM_BlueprintFunctionLibrary.h"


// Sets default values
AGM_Projectile::AGM_Projectile()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	
	bReplicates=true;
	
	ProjectileMovement=CreateDefaultSubobject<UProjectileMovementComponent>("ProjectileMovement");
}

void AGM_Projectile::NotifyActorBeginOverlap(AActor* OtherActor)
{
	Super::NotifyActorBeginOverlap(OtherActor);
	if (!HasAuthority()) {return;}
	
	FGameplayEventData Payload;
	Payload.Target=OtherActor;
	Payload.Instigator=GetOwner();
	
	UGM_BlueprintFunctionLibrary::SendDamageEventToPlayer(
		OtherActor,
		Payload,
		DamageEffect,
		GMTags::SetByCaller::Projectile,
		Damage,
		GMTags::None
	);
	SpawnEffects();
	Destroy();
}

