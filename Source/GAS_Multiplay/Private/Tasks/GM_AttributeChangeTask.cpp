// practice


#include "Tasks/GM_AttributeChangeTask.h"
#include "AbilitySystem/GM_AbilitySystemComponent.h"

UGM_AttributeChangeTask* UGM_AttributeChangeTask::ListenForAttributeChange(UAbilitySystemComponent* AbilitySystemComponent, FGameplayAttribute Attribute)
{
	UGM_AttributeChangeTask* AttributeChangeTask{ NewObject<UGM_AttributeChangeTask>() };

	AttributeChangeTask->ASC = AbilitySystemComponent;
	AttributeChangeTask->AttributeToListenFor = Attribute;
	if (!IsValid(AbilitySystemComponent))
	{
		AttributeChangeTask->RemoveFromRoot();
		return nullptr;
	}

	AbilitySystemComponent->GetGameplayAttributeValueChangeDelegate(Attribute).AddUObject(
		AttributeChangeTask, &UGM_AttributeChangeTask::OnAttributeChange
	);

	return AttributeChangeTask;
}

void UGM_AttributeChangeTask::EndTask()
{
	if (!ASC.IsValid()) { return; }

	ASC->GetGameplayAttributeValueChangeDelegate(AttributeToListenFor).RemoveAll(this);
	SetReadyToDestroy();
	MarkAsGarbage();
}

void UGM_AttributeChangeTask::OnAttributeChange(const FOnAttributeChangeData& Data)
{
	OnAttributeChangeDelegate.Broadcast(Data.Attribute, Data.OldValue, Data.NewValue);
}


