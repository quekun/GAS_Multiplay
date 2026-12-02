// practice


#include "AbilitySystem/Abilities/Player/GM_Primary.h"
#include "Engine/OverlapResult.h"
#include "AbilitySystemBlueprintLibrary.h"
#include "GameplayTags/GMTags.h"


void UGM_Primary::SendEventToActor(const TArray<AActor*>& HitActors)
{
	for (AActor*  HitActor : HitActors)
	{
		FGameplayEventData PayLoad;
		PayLoad.Instigator = GetAvatarActorFromActorInfo();
		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(
			HitActor,
			GMTags::Events::Enemy::HitReact,
			PayLoad
		);
	}
}






