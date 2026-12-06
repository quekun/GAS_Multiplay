// practice


#include "UI/GM_WidgetComponent.h"
#include "UI/GM_AttributeWidget.h"
#include "Blueprint/WidgetTree.h"

#include "Character/CharacterBase.h"
#include "AbilitySystem/GM_AbilitySystemComponent.h"

void UGM_WidgetComponent::BeginPlay()
{
	Super::BeginPlay();
	/*get instances */
	InitailiseAbilitySystemData();

	/* check whether ASC initialised successfully on the client */
	if (!IsASCInitialised())
	{
		/* fail ,wait for initiailise */
		if (CharacterRef.IsValid())
		{
			CharacterRef->OnASCInitialisedDelegate.AddUniqueDynamic(this, &ThisClass::OnASCInitialised);
		}
		return;
	}

	/* check whether Attributes initialised successfully on the client */
	if (!ASRef->bAttributesInitialised)
	{
		/* fail ,wait for initiailise */
		ASRef->OnAttributesInitialisedDelegate.AddUniqueDynamic(this, &ThisClass::OnAttributesInitialised);
		return;
	}
	
	BindToAttributeWidget();
}


void UGM_WidgetComponent::InitailiseAbilitySystemData()
{
	CharacterRef = Cast<ACharacterBase>(GetOwner());
	if (!CharacterRef.IsValid()) { return; }
	ASCRef = Cast<UGM_AbilitySystemComponent>(CharacterRef->GetAbilitySystemComponent());
	ASRef = Cast<UGM_AttributeSet>(CharacterRef->GetAttributeSet());
}

bool UGM_WidgetComponent::IsASCInitialised()
{
	return ASCRef.IsValid()&&ASRef.IsValid();
}

void UGM_WidgetComponent::OnASCInitialised(UAbilitySystemComponent* ASC, UAttributeSet* AS)
{
	if (CharacterRef.IsValid())
	{
		CharacterRef->OnASCInitialisedDelegate.RemoveDynamic(this, &ThisClass::OnASCInitialised);
	}

	ASCRef = Cast<UGM_AbilitySystemComponent>(ASC);
	ASRef = Cast<UGM_AttributeSet>(AS);

	if (!IsASCInitialised()) { return; }

	if (!ASRef->bAttributesInitialised)
	{
		ASRef->OnAttributesInitialisedDelegate.AddUniqueDynamic(this, &ThisClass::OnAttributesInitialised);
	}
	else
	{
		BindToAttributeWidget();
	}
}

void UGM_WidgetComponent::OnAttributesInitialised()
{
	if (ASRef.IsValid())
	{
		ASRef->OnAttributesInitialisedDelegate.RemoveDynamic(this, &ThisClass::OnAttributesInitialised);
	}
	BindToAttributeWidget();
}

void UGM_WidgetComponent::BindToAttributeWidget()
{
	if (!bCanBindToAttributeChange) { return; }
	if (!IsASCInitialised()) { return; }

	UUserWidget* UserWidget = GetUserWidgetObject();
	if (!IsValid(UserWidget) || !IsValid(UserWidget->WidgetTree))
	{
		return;
	}

	bCanBindToAttributeChange = false;

	for (const TTuple<FGameplayAttribute, FGameplayAttribute>& Pair : AttributeMap)
	{
		/*bind parent widget*/
		BindToSingleAttributeWidget(UserWidget, Pair);

		/*bind child widget*/
		UserWidget->WidgetTree->ForEachWidget(
			[this,&Pair](UWidget* ChildWidget)
			{
				BindToSingleAttributeWidget(ChildWidget, Pair);
			}
		);
	}
}

void UGM_WidgetComponent::BindToSingleAttributeWidget(UWidget* ChildWidget,const TTuple<FGameplayAttribute, FGameplayAttribute>& Pair)
{
	UGM_AttributeWidget* AttributeWidget{ Cast<UGM_AttributeWidget>(ChildWidget) };
	if (!IsValid(AttributeWidget)) { return; }
	if (!AttributeWidget->MatchesAttributes(Pair)) { return; }
	AttributeWidget->Avatar=CharacterRef;
	
	/* initial and update */
	AttributeWidget->OnAttributeChanged(
		Pair.Key.GetNumericValue(ASRef.Get()),
		Pair.Value.GetNumericValue(ASRef.Get()),
		0.f
	);
	
	/* bind update */
	const FGameplayAttribute AttributeKey = Pair.Key;
	const FGameplayAttribute MaxAttributeValue = Pair.Value;
	const TWeakObjectPtr<UGM_AttributeSet> WeakAS = ASRef;

	ASCRef->GetGameplayAttributeValueChangeDelegate(AttributeKey).AddWeakLambda(
		AttributeWidget,
		[AttributeWidget, WeakAS, AttributeKey, MaxAttributeValue](const FOnAttributeChangeData& ChangeData)
		{
			if (!IsValid(AttributeWidget) || !WeakAS.IsValid()) { return; }
			AttributeWidget->OnAttributeChanged(
				AttributeKey.GetNumericValue(WeakAS.Get()),
				MaxAttributeValue.GetNumericValue(WeakAS.Get()),
				ChangeData.OldValue
			);
		}
	);
}
