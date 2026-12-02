// practice


#include "AbilitySystem/GM_AbilitySystemComponent.h"
#include "GameplayTags/GMTags.h"

void UGM_AbilitySystemComponent::OnGiveAbility(FGameplayAbilitySpec& AbilitySpec)
{
	Super::OnGiveAbility(AbilitySpec);
	HandleAutoActivateAbility(AbilitySpec);
}

void UGM_AbilitySystemComponent::OnRep_ActivateAbilities()
{
	Super::OnRep_ActivateAbilities();

	FScopedAbilityListLock(*this);
	for (const FGameplayAbilitySpec& AbilitySpec : GetActivatableAbilities())
	{
		HandleAutoActivateAbility(AbilitySpec);
	}
}

void UGM_AbilitySystemComponent::SetAbilityLevel(TSubclassOf<UGameplayAbility> Ability, int32 NewLevel)
{
	
	if (IsValid(GetAvatarActor()) && GetAvatarActor()->HasAuthority())
	{
		if (FGameplayAbilitySpec* AbilitySpec{ FindAbilitySpecFromClass(Ability) })
		{
			AbilitySpec->Level = NewLevel;
			MarkAbilitySpecDirty(*AbilitySpec);
		}
	}
}

void UGM_AbilitySystemComponent::AddAbilityLevel(TSubclassOf<UGameplayAbility> Ability, int32 AddLevel)
{
	if (IsValid(GetAvatarActor()) && GetAvatarActor()->HasAuthority())
	{
		if (FGameplayAbilitySpec * AbilitySpec{ FindAbilitySpecFromClass(Ability) })
		{
			AbilitySpec->Level += AddLevel;
			MarkAbilitySpecDirty(*AbilitySpec);
		}
	}
}

void UGM_AbilitySystemComponent::HandleAutoActivateAbility(const FGameplayAbilitySpec& AbilitySpec)
{
	if (!IsValid(AbilitySpec.Ability)) { return; }
	
	for (const FGameplayTag& Tag : AbilitySpec.Ability->GetAssetTags())
	{
		if (Tag.MatchesTagExact(GMTags::GMAbilities::ActivateOnGiven))
		{
			TryActivateAbility(AbilitySpec.Handle);
			return;
		}
	}
}
