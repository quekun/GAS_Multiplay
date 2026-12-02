// practice


#include "AbilitySystem/AbilityTasks/GM_WaitGameplayEvent.h"


void UGM_WaitGameplayEvent::StartActivation()
{
	Activate();
}

UGM_WaitGameplayEvent* UGM_WaitGameplayEvent::WaitGameplayEventToActor(AActor* TargetActor, FGameplayTag EventTag,
                                                                       bool OnlyTriggerOnce, bool OnlyMatchExact)
{
	UGM_WaitGameplayEvent* MyObj = NewObject<UGM_WaitGameplayEvent>();
	MyObj->SetAbilityActor(TargetActor);
	MyObj->Tag = EventTag;
	MyObj->OnlyTriggerOnce = OnlyTriggerOnce;
	MyObj->OnlyMatchExact = OnlyMatchExact;
	return MyObj;
}
