// practice


#include "Player/GM_PlayerState.h"
#include "AbilitySystem/GM_AbilitySystemComponent.h"
#include "AbilitySystem/GM_AttributeSet.h"
AGM_PlayerState::AGM_PlayerState()
{
	SetNetUpdateFrequency(100.f);
	AbilitySystemComponent = CreateDefaultSubobject<UGM_AbilitySystemComponent>("AbilitySystemComponent");
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Mixed);

	AttributeSet = CreateDefaultSubobject<UGM_AttributeSet>("AttributeSet");
}


UAbilitySystemComponent* AGM_PlayerState::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

UAttributeSet* AGM_PlayerState::GetAttributeSet()
{
	return AttributeSet;
}
