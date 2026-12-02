// practice


#include "AbilitySystem/Abilities/Enemy/GM_HitReact.h"

void UGM_HitReact::CacheHitDirectionVectors(AActor* Instigator)
{
	AvatarForward = GetAvatarActorFromActorInfo()->GetActorForwardVector();

	ToInstigator = Instigator->GetActorLocation() -
		GetAvatarActorFromActorInfo()->GetActorLocation();
	ToInstigator.Normalize();
}
