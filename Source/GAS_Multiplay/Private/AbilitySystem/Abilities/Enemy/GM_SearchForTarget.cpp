// practice


#include "AbilitySystem/Abilities/Enemy/GM_SearchForTarget.h"

#include "AbilitySystemComponent.h"
#include "AIController.h"
#include "Abilities/Async/AbilityAsync_WaitGameplayEvent.h"
#include "Abilities/Tasks/AbilityTask_WaitDelay.h"
#include "AbilitySystem/AbilityTasks/GM_WaitGameplayEvent.h"
#include "Character/EnemyCharacter.h"
#include "GameplayTags/GMTags.h"
#include "Kismet/KismetMathLibrary.h"
#include "Tasks/AITask_MoveTo.h"
#include "Utils/GM_BlueprintFunctionLibrary.h"

UGM_SearchForTarget::UGM_SearchForTarget()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::ServerOnly;
}

void UGM_SearchForTarget::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	EnemyRef = Cast<AEnemyCharacter>(GetAvatarActorFromActorInfo());
	if (!EnemyRef.IsValid()) { return; }

	AIControllerRef = Cast<AAIController>(EnemyRef->GetController());
	if (!AIControllerRef.IsValid()) { return; }

	StartSearch();

	WaitGameplayEventTask=UGM_WaitGameplayEvent::WaitGameplayEventToActor(
		GetAvatarActorFromActorInfo(),
		GMTags::Events::Enemy::EndAttack
		);
	WaitGameplayEventTask->EventReceived.AddDynamic(this, &UGM_SearchForTarget::OnEventReceive);
	WaitGameplayEventTask->StartActivation();
}

void UGM_SearchForTarget::OnEventReceive(FGameplayEventData EventData)
{
	if (EnemyRef->GetIsAlive()&&!EnemyRef->bIsBeingLaunched)
	{
		StartSearch();
	}
}

void UGM_SearchForTarget::StartSearch()
{
	const double DelayTime{UKismetMathLibrary::RandomFloatInRange(EnemyRef->MinAttackDelay,EnemyRef->MaxAttackDelay)};
	WaitSearchDelayTask=UAbilityTask_WaitDelay::WaitDelay(this,DelayTime);
	WaitSearchDelayTask->OnFinish.AddDynamic(this, &UGM_SearchForTarget::OnFinished);
	WaitSearchDelayTask->Activate();
}

void UGM_SearchForTarget::OnFinished()
{
	if (!IsValid(EnemyRef.Get())) {return;}
	Target=Cast<ACharacterBase>(UGM_BlueprintFunctionLibrary::FindClosestActorsWithTag(
	EnemyRef.Get(),
	GetAvatarActorFromActorInfo()->GetActorLocation(),
	GMTags::Player,
	EnemyRef->SearchRange
		).Target.Get()
	);
	if (!Target.IsValid()|| !EnemyRef->GetIsAlive())
	{
		StartSearch();
		return;
	}
	
	if (Target->GetIsAlive())
	{
		MoveAndAttack();
	}
	else
	{
		StartSearch();
	}
}

void UGM_SearchForTarget::MoveAndAttack()
{
	if (!EnemyRef.IsValid())
	{
		StartSearch();
		return;
	}
	
	if (!AIControllerRef.IsValid()) {return;}
	
	MoveToTask=UAITask_MoveTo::AIMoveTo(
		AIControllerRef.Get(),
		GetAvatarActorFromActorInfo()->GetActorLocation(),
		Target.Get(),
		EnemyRef->Acceptance
	);
	MoveToTask->OnMoveTaskFinished.AddUObject(this, &UGM_SearchForTarget::OnMoveTaskFinished);
	MoveToTask->ConditionalPerformMove();
}

void UGM_SearchForTarget::OnMoveTaskFinished(TEnumAsByte<EPathFollowingResult::Type> Result,
	AAIController* AIController)
{
	if (Result!=EPathFollowingResult::Success)
	{
		StartSearch();
		return;
	}
	Attack();
}

void UGM_SearchForTarget::Attack()
{
	EnemyRef->RotateToTarget(Target.Get());
	
	WaitAttackDelayTask=UAbilityTask_WaitDelay::WaitDelay(this,EnemyRef->GetTimelineLength());
	WaitAttackDelayTask->OnFinish.AddDynamic(this, &UGM_SearchForTarget::OnRotateFinished);
	WaitAttackDelayTask->Activate();
}

void UGM_SearchForTarget::OnRotateFinished() 
{
	if (!EnemyRef.IsValid() || !EnemyRef->GetIsAlive())
	{
		StartSearch();
		return;
	}
	
	GetAbilitySystemComponentFromActorInfo()->TryActivateAbilitiesByTag(
		FGameplayTag{GMTags::GMAbilities::Enemy::Attack}.GetSingleTagContainer()
	);
}
