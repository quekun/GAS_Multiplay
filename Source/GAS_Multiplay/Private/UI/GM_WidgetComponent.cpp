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
		CharacterRef->OnASCInitialisedDelegate.AddDynamic(this, &ThisClass::OnASCInitialised);
		return;
	}

	/* check whether Attributes initialised successfully on the client */
	if (!ASRef->bAttributesInitialised)
	{
		/* fail ,wait for initiailise */
		ASRef->OnAttributesInitialisedDelegate.AddDynamic(this, &ThisClass::OnAttributesInitialised);
		return;
	}
	
	BindToAttributeWidget();
}


void UGM_WidgetComponent::InitailiseAbilitySystemData()
{
	CharacterRef = Cast<ACharacterBase>(GetOwner());
	ASCRef = Cast<UGM_AbilitySystemComponent>(CharacterRef->GetAbilitySystemComponent());
	ASRef=Cast<UGM_AttributeSet>(CharacterRef->GetAttributeSet());
}

bool UGM_WidgetComponent::IsASCInitialised()
{
	return ASCRef.IsValid()&&ASRef.IsValid();
}

void UGM_WidgetComponent::OnASCInitialised(UAbilitySystemComponent* ASC, UAttributeSet* AS)
{
	ASCRef = Cast<UGM_AbilitySystemComponent>(ASC);
	ASRef = Cast<UGM_AttributeSet>(AS);

	if (!IsASCInitialised()) { return; }

	if (!ASRef->bAttributesInitialised)
	{
		ASRef->OnAttributesInitialisedDelegate.AddDynamic(this, &ThisClass::OnAttributesInitialised);
	}
	else
	{
		BindToAttributeWidget();
	}
}

void UGM_WidgetComponent::OnAttributesInitialised()
{
	BindToAttributeWidget();
}

void UGM_WidgetComponent::BindToAttributeWidget()
{
	for (const TTuple<FGameplayAttribute, FGameplayAttribute>& Pair : AttributeMap)
	{
		/*bind parent widget*/
		BindToSingleAttributeWidget(GetUserWidgetObject(), Pair);

		/*bind child widget*/
		GetUserWidgetObject()->WidgetTree->ForEachWidget(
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
	ASCRef->GetGameplayAttributeValueChangeDelegate(Pair.Key).AddLambda(
		[this, &Pair, AttributeWidget](const FOnAttributeChangeData& ChangeData)
		{
			AttributeWidget->OnAttributeChanged(
				Pair.Key.GetNumericValue(ASRef.Get()),
				Pair.Value.GetNumericValue(ASRef.Get()),
				ChangeData.OldValue
			);
		}
	);
}
