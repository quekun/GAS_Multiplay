// practice


#include "Character/EnemyCharacter.h"
#include "AbilitySystem/GM_AbilitySystemComponent.h"
#include "AbilitySystem/GM_AttributeSet.h"
#include "AIController.h"

// Sets default values
AEnemyCharacter::AEnemyCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	AbilitySystemComponent = CreateDefaultSubobject<UGM_AbilitySystemComponent>("AbilitySystemComponent");
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);

	AttributeSet = CreateDefaultSubobject<UGM_AttributeSet>("AttributeSet");
}

UAbilitySystemComponent* AEnemyCharacter::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

UAttributeSet* AEnemyCharacter::GetAttributeSet() const
{
	return AttributeSet;
}

// Called when the game starts or when spawned
void AEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();
	if (!IsValid(GetAbilitySystemComponent())) { return; }

	/*Initailise ASC*/
	GetAbilitySystemComponent()->InitAbilityActorInfo(this, this);
	OnASCInitialisedDelegate.Broadcast(GetAbilitySystemComponent(), GetAttributeSet());

	if (!HasAuthority()) { return; }

	/* give ability ,not activate*/
	GiveStartupAbilites();

	InitialiseAttributes();

	UGM_AttributeSet* AS{ Cast<UGM_AttributeSet>(GetAttributeSet()) };
	if (IsValid(AS))
	{
		GetAbilitySystemComponent()->GetGameplayAttributeValueChangeDelegate(AS->
			GetHealthAttribute()).AddUObject(this, &ThisClass::OnHealthChanged);
	}
}


void AEnemyCharacter::HandleDeath()
{
	Super::HandleDeath();
	AAIController* AIController = GetController<AAIController>();
	if (IsValid(AIController))
	{
		AIController->StopMovement();
	}
}


