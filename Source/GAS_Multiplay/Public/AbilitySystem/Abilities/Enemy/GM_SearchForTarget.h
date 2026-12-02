// practice

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/GM_GameplayAbility.h"


#include "GM_SearchForTarget.generated.h"

namespace EPathFollowingResult
{
	enum Type : int;
}

class UAITask_MoveTo;
class ACharacterBase;
class UAbilityTask_WaitDelay;
class UGM_WaitGameplayEvent;
class AAIController;
class AEnemyCharacter;

/**
 * 
 */
UCLASS()
class GAS_MULTIPLAY_API UGM_SearchForTarget : public UGM_GameplayAbility
{
	GENERATED_BODY()
	
public:
	UGM_SearchForTarget();

	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

	TWeakObjectPtr<AEnemyCharacter> EnemyRef;

	TWeakObjectPtr<AAIController> AIControllerRef;
	
	TWeakObjectPtr<ACharacterBase> Target;

private:
	void StartSearch();
	
	UPROPERTY()
	TObjectPtr<UGM_WaitGameplayEvent> WaitGameplayEventTask;
	
	UPROPERTY()
	TObjectPtr<UAbilityTask_WaitDelay> WaitSearchDelayTask;
	
	UPROPERTY()
	TObjectPtr<UAbilityTask_WaitDelay> WaitAttackDelayTask;
	
	UPROPERTY()
	TObjectPtr<UAITask_MoveTo> MoveToTask;
	
	UFUNCTION()
	void OnEventReceive(FGameplayEventData EventData);
	
	UFUNCTION()
	void OnFinished();
	
	void MoveAndAttack();
	
	UFUNCTION()
	void OnMoveTaskFinished(TEnumAsByte<EPathFollowingResult::Type> Result, AAIController* AIController);
	
	void Attack();
	
	UFUNCTION()
	void OnRotateFinished() ;
};




