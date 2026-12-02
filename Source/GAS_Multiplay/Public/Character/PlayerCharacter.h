// practice

#pragma once

#include "CoreMinimal.h"
#include "Character/CharacterBase.h"

#include "PlayerCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UInputComponent;
class UInputAction;
struct FInputActionValue;
class UAbilitySystemComponent;
struct FGameplayTag;
/**
 * 
 */

UCLASS()
class GAS_MULTIPLAY_API APlayerCharacter : public ACharacterBase
{
	GENERATED_BODY()
	
public:
	APlayerCharacter();

	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;

	/**  not to call manually  **/
	virtual void PossessedBy(AController* NewController) override;

	virtual void OnRep_PlayerState() override;


	virtual UAttributeSet* GetAttributeSet() const override;
	/** Jump Input Action */
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* JumpAction;

	/** Move Input Action */
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* MoveAction;

	/** Look Input Action */
	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* LookAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* PrimaryAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* SecondaryAction;

	UPROPERTY(EditAnywhere, Category = "Input")
	UInputAction* TertiaryAction;

	/** Handles move inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category = "Input")
	virtual void DoMove(float Right, float Forward);

	/** Handles look inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category = "Input")
	virtual void DoLook(float Yaw, float Pitch);

	/** Handles jump pressed inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category = "Input")
	virtual void DoJumpStart();

	/** Handles jump pressed inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category = "Input")
	virtual void DoJumpEnd();

protected:
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	/** Called for movement input */
	void Move(const FInputActionValue& Value);

	/** Called for looking input */
	void Look(const FInputActionValue& Value);

	void Primary(const FInputActionValue& Value);

	void Secondary(const FInputActionValue& Value);

	void Tertiary(const FInputActionValue& Value);

private:
	
	UPROPERTY(VisibleAnywhere, Category = "Camera")
	TObjectPtr<class USpringArmComponent> CameraBoom;

	UPROPERTY(VisibleAnywhere, Category = "Camera")
	TObjectPtr<class UCameraComponent> FollowCamera;

	void ActivateAbility(const FGameplayTag& GameplayTag);
};
