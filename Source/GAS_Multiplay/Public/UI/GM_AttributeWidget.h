// practice

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "AbilitySystem/GM_AttributeSet.h"

#include "GM_AttributeWidget.generated.h"

class ACharacterBase;
/**
 * 
 */
UCLASS()
class GAS_MULTIPLAY_API UGM_AttributeWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GM|GAS")
	FGameplayAttribute Attribute;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GM|GAS")
	FGameplayAttribute MaxAttribute;

	bool MatchesAttributes(const TTuple<FGameplayAttribute, FGameplayAttribute>& Pair) const;

	UPROPERTY(BlueprintReadOnly,Category="GM|GAS")
	TWeakObjectPtr<ACharacterBase> Avatar;
	
	UFUNCTION(BlueprintImplementableEvent)
	void OnAttributeChanged(const float NewValue,const float NewMaxValue,float OldValue);
};
