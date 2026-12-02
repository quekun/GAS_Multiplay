// practice

#pragma once

#include "CoreMinimal.h"
#include "Components/WidgetComponent.h"
#include "AbilitySystem/GM_AttributeSet.h"

#include "GM_WidgetComponent.generated.h"

class UGM_AbilitySystemComponent;
class ACharacterBase;
/**
 * 
 */
UCLASS()
class GAS_MULTIPLAY_API UGM_WidgetComponent : public UWidgetComponent
{
	GENERATED_BODY()

public:
	bool bCanBindToAttributeChange{ true };

protected:
	virtual void BeginPlay() override;

	void BindToAttributeWidget();

	void BindToSingleAttributeWidget(UWidget* ChildWidget, const TTuple<FGameplayAttribute, FGameplayAttribute>& Pair);

	UPROPERTY(EditAnywhere,BlueprintReadOnly)
	TMap<FGameplayAttribute, FGameplayAttribute> AttributeMap;
private:
	TWeakObjectPtr<UGM_AbilitySystemComponent> ASCRef;
	TWeakObjectPtr<UGM_AttributeSet> ASRef;
	TWeakObjectPtr<ACharacterBase> CharacterRef;

	void InitailiseAbilitySystemData();

	bool IsASCInitialised();

	UFUNCTION()
	void OnASCInitialised(class UAbilitySystemComponent* ASC,class UAttributeSet* AS);

	UFUNCTION()
	void OnAttributesInitialised();
};
