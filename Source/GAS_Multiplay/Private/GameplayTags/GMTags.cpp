// practice


#include "GameplayTags/GMTags.h"

namespace GMTags
{
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(None,"GMTags.None","Tag for the None Event");
	namespace SetByCaller
	{
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Projectile,"GMTags.SetByCaller.Projectile","Tag for the SetByProjectile");
	}
	namespace GMAbilities
	{
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Primary,"GMTags.GMAbilities.Primary","Tag for the Primary Ability");
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Secondary, "GMTags.GMAbilities.Secondary", "Tag for the Secondary Ability");
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(Tertiary, "GMTags.GMAbilities.Tertiary", "Tag for the Tertiary Ability");
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(ActivateOnGiven, "GMTags.GMAbilities.ActivateOnGiven", "Tag for the ActivateOnGiven Ability");
		namespace Enemy
		{
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(Attack,"GMTags.GMAbilities.Enemy.Attack","Tag for the Enemy Attack Ability");
		}
	}

	namespace Events
	{
		namespace Player
		{
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(HitReact,"GMTags.Events.Player.HitReact","Tag for the HitReact Event");
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(Death,"GMTags.Events.Player.Death","Tag for the Death Event");
		}
		namespace Enemy
		{
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(HitReact,"GMTags.Events.Enemy.HitReact","Tag for the HitReact Event");
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(EndAttack,"GMTags.Events.Enemy.EndAttack","Tag for the End Attack");
			UE_DEFINE_GAMEPLAY_TAG_COMMENT(MeleeAttackHit,"GMTags.Events.Enemy.MeleeAttackHit","Tag for the Melee Attack Hit")
		}
		UE_DEFINE_GAMEPLAY_TAG_COMMENT(KillScored, "GMTags.Events.KillScored", "Tag for the KillScored Event");
	}
}