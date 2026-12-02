// practice

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/GM_AttributeSet.h"
#include "Kismet/BlueprintAsyncActionBase.h"
#include "GM_AttributeChangeTask.generated.h"


DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FOnAttributeChangeSignature, FGameplayAttribute, Attribute, float, OldValue, float, NewValue);

struct FGameplayAttribute;
class UGM_AbilitySystemComponent;
/**
 * 
 */
UCLASS(BlueprintType, meta = (ExposedAsyncProxy=AsyncTask))
class GAS_MULTIPLAY_API UGM_AttributeChangeTask : public UBlueprintAsyncActionBase
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable)
	FOnAttributeChangeSignature OnAttributeChangeDelegate;

	UFUNCTION(BlueprintCallable, meta = (BlueprintInternalUseOnly="True"))
	static UGM_AttributeChangeTask* ListenForAttributeChange(UAbilitySystemComponent* AbilitySystemComponent, FGameplayAttribute Attribute);

	UFUNCTION(BlueprintCallable)
	void EndTask();

	void OnAttributeChange(const FOnAttributeChangeData& Data);

	TWeakObjectPtr<UAbilitySystemComponent> ASC;

	FGameplayAttribute AttributeToListenFor;
};
