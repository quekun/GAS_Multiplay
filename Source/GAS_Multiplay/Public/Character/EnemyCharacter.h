// practice

#pragma once

#include "CoreMinimal.h"
#include "Character/CharacterBase.h"

#include "EnemyCharacter.generated.h"

class UAttributeSet;
class UGM_AbilitySystemComponent;

UCLASS()
class GAS_MULTIPLAY_API AEnemyCharacter : public ACharacterBase
{
	GENERATED_BODY()

public:
	AEnemyCharacter();

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	virtual UAttributeSet* GetAttributeSet() const override;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GM|AI")
	float Acceptance{ 500.f };

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GM|AI")
	float MinAttackDelay{ 0.1f };

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "GM|AI")
	float MaxAttackDelay{ 0.5f };

	virtual void HandleDeath();
	
	UFUNCTION(BlueprintImplementableEvent)
	void RotateToTarget(AActor* TargetActor);
	
	UFUNCTION(BlueprintImplementableEvent)
	float GetTimelineLength();
protected:

	virtual void BeginPlay() override;

public:	

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "GAS")
	TObjectPtr<UGM_AbilitySystemComponent> AbilitySystemComponent;
	

	UPROPERTY()
	TObjectPtr<UAttributeSet> AttributeSet;
};
