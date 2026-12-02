// practice

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"

#include "CharacterBase.generated.h"

namespace GMTags
{
	extern GAS_MULTIPLAY_API const FName Player;
}


class UAttributeSet;
class UGameplayEffect;
class UGameplayAbility;
struct FOnAttributeChangeData;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnASCInitialisedSignature,
	UAbilitySystemComponent*, ASC,
	UAttributeSet*, AS);

UCLASS(Abstract)
class GAS_MULTIPLAY_API ACharacterBase : public ACharacter, public IAbilitySystemInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ACharacterBase();

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	void InitialiseAttributes();

	virtual UAttributeSet* GetAttributeSet() const { return nullptr; }

	FOnASCInitialisedSignature OnASCInitialisedDelegate;

	bool GetIsAlive() { return bIsAlive; }
	void SetIsAlive(bool AliveStats) { bIsAlive = AliveStats; }

	UFUNCTION(BlueprintCallable)
	virtual void HandleRespawn();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	
	
	
	bool bResetAttributeEffect{ false };

	UFUNCTION(BlueprintCallable)
	void ResetAttributes();
	
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Replicated)
	bool bIsBeingLaunched{ false };
	
	void StopMovementUntilLand();
	
	UFUNCTION()
	void OnLand(const FHitResult& Hit);
	
	UPROPERTY(EditAnywhere,BlueprintReadOnly,Category = "GM|AI")
	float SearchRange{1000.f};
protected:
	void GiveStartupAbilites();

	void OnHealthChanged(const FOnAttributeChangeData& ChangeData);


	UFUNCTION(BlueprintCallable)
	virtual void HandleDeath();


private:
	UPROPERTY(EditAnywhere, Category = "GM|GAS")
	TArray<TSubclassOf<UGameplayAbility>> StartupAbilities;

	UPROPERTY(EditDefaultsOnly, Category = "GM|GAS")
	TSubclassOf<UGameplayEffect> InitialiseAttributeEffect;

	UPROPERTY(EditDefaultsOnly, Category = "GM|GAS")
	TSubclassOf<UGameplayEffect> ResetAttributeEffect;

	UPROPERTY(BlueprintReadOnly, meta = (AllowPrivateAccess="True"),Replicated)
	bool bIsAlive{ true };
};
