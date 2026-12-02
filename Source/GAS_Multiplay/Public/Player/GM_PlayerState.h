// practice

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "AbilitySystemInterface.h"


#include "GM_PlayerState.generated.h"

class UAttributeSet;
class UGM_AbilitySystemComponent;
/**
 * 
 */
UCLASS()
class GAS_MULTIPLAY_API AGM_PlayerState : public APlayerState, public IAbilitySystemInterface
{
	GENERATED_BODY()
	
public:
	AGM_PlayerState();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GM|GAS")
	TObjectPtr<UGM_AbilitySystemComponent> AbilitySystemComponent;

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	UAttributeSet* GetAttributeSet();

private:
	UPROPERTY()
	TObjectPtr<UAttributeSet> AttributeSet;
};
