// practice


#include "Character/CharacterBase.h"
#include "AbilitySystemComponent.h"
#include "AIController.h"
#include "GameplayTags/GMTags.h"
#include "Net/UnrealNetwork.h"

namespace GMTags
{
	const FName Player{ FName("Player") };
}
// Sets default values

ACharacterBase::ACharacterBase()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	//for bone updates on a delicated server
	GetMesh()->VisibilityBasedAnimTickOption = EVisibilityBasedAnimTickOption::AlwaysTickPoseAndRefreshBones;
}

UAbilitySystemComponent* ACharacterBase::GetAbilitySystemComponent() const
{
	return nullptr;
}

void ACharacterBase::InitialiseAttributes()
{
	checkf(IsValid(InitialiseAttributeEffect), TEXT("InitialiseAttributeEffect Null"));

	FGameplayEffectContextHandle EffectContextHandle{
		GetAbilitySystemComponent()->MakeEffectContext()
	};

	FGameplayEffectSpecHandle EffectSpecHandle{
		GetAbilitySystemComponent()->MakeOutgoingSpec(
			InitialiseAttributeEffect,
			1.f,
			EffectContextHandle
		)
	};
	
	GetAbilitySystemComponent()->ApplyGameplayEffectSpecToSelf(*EffectSpecHandle.Data.Get());
}


void ACharacterBase::StopMovementUntilLand()
{
	bIsBeingLaunched=true;
	//Is Enemy
	AAIController* AIController = GetController<AAIController>();
	if (IsValid(AIController))
	{
		AIController->StopMovement();
		
		if (!LandedDelegate.IsAlreadyBound(this,&ACharacterBase::OnLand))
		{
			LandedDelegate.AddDynamic(this,&ACharacterBase::OnLand);
		}
	}
	//Is Player
	else
	{
		
	}
}

void ACharacterBase::OnLand(const FHitResult& Hit)
{
	bIsBeingLaunched=false;
	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(this,
			GMTags::Events::Enemy::EndAttack,FGameplayEventData());
	LandedDelegate.RemoveAll(this);
}

void ACharacterBase::GiveStartupAbilites()
{
	for (const auto& Ability: StartupAbilities)
	{
		FGameplayAbilitySpec AbilitySpec(Ability);
		GetAbilitySystemComponent()->GiveAbility(Ability);
	}
}

void ACharacterBase::OnHealthChanged(const FOnAttributeChangeData& ChangeData)
{
	if (ChangeData.NewValue < 0.f)
	{
		HandleDeath();
	}
}

void ACharacterBase::HandleDeath()
{
	bIsAlive = false;
}

void ACharacterBase::HandleRespawn()
{
	bIsAlive = true;
}

void ACharacterBase::ResetAttributes()
{
	const UWorld* World = GetWorld();
	if (!IsValid(World) || World->bIsTearingDown) { return; }
	if (!IsValid(ResetAttributeEffect)) { return; }
	UAbilitySystemComponent* ASC {GetAbilitySystemComponent()};
	if (!IsValid(ASC)) {return;}
	
	FGameplayEffectContextHandle EffectContextHandle{
		ASC->MakeEffectContext()
	};

	FGameplayEffectSpecHandle EffectSpecHandle{
		ASC->MakeOutgoingSpec(
			ResetAttributeEffect,
			1.f,
			EffectContextHandle
		)
	};

	ASC->ApplyGameplayEffectSpecToSelf(*EffectSpecHandle.Data.Get());
}

void ACharacterBase::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);
	DOREPLIFETIME(ThisClass, bIsAlive);
	DOREPLIFETIME(ThisClass,bIsBeingLaunched);
}




