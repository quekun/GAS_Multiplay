// practice


#include "Character/PlayerCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Player/GM_PlayerState.h"
#include "AbilitySystemComponent.h"
#include "GameplayTags/GMTags.h"
#include "GameplayTagContainer.h"
#include "AbilitySystem/GM_AttributeSet.h"

#include "GameFramework/Controller.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"

APlayerCharacter::APlayerCharacter()
{

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 600.0f;
	CameraBoom->bUsePawnControlRotation = true;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom);
	FollowCamera->bUsePawnControlRotation = false;

	Tags.Add(GMTags::Player);
}

UAbilitySystemComponent* APlayerCharacter::GetAbilitySystemComponent() const
{
	
	AGM_PlayerState* GMPlayerState = Cast<AGM_PlayerState>(GetPlayerState());
	if (IsValid(GMPlayerState))
	{
		return GMPlayerState->GetAbilitySystemComponent();
	}
	return nullptr;
}

void APlayerCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	if(IsValid(GetAbilitySystemComponent()))
	{
		/*Initailise ASC*/
		GetAbilitySystemComponent()->InitAbilityActorInfo(GetPlayerState(), this);
		OnASCInitialisedDelegate.Broadcast(GetAbilitySystemComponent(), GetAttributeSet());

		/* give ability ,not activate*/
		GiveStartupAbilites();

		//auto replicate not need to do in OnRep_PlayerState()

		InitialiseAttributes();

		UGM_AttributeSet* AS{ Cast<UGM_AttributeSet>(GetAttributeSet()) };
		if (IsValid(AS))
		{
			GetAbilitySystemComponent()->GetGameplayAttributeValueChangeDelegate(AS->
				GetHealthAttribute()).AddUObject(this, &ThisClass::OnHealthChanged);
		}
	}
}

void APlayerCharacter::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();

	if (IsValid(GetAbilitySystemComponent()))
	{
		GetAbilitySystemComponent()->InitAbilityActorInfo(GetPlayerState(), this);
		OnASCInitialisedDelegate.Broadcast(GetAbilitySystemComponent(), GetAttributeSet());

		UGM_AttributeSet* AS{ Cast<UGM_AttributeSet>(GetAttributeSet()) };
		if (IsValid(AS))
		{
			GetAbilitySystemComponent()->GetGameplayAttributeValueChangeDelegate(AS->
				GetHealthAttribute()).AddUObject(this, &ThisClass::OnHealthChanged);
		}
	}
}

UAttributeSet* APlayerCharacter::GetAttributeSet() const
{
	AGM_PlayerState* GMPlayerState = Cast<AGM_PlayerState>(GetPlayerState());
	if (IsValid(GMPlayerState))
	{
		return GMPlayerState->GetAttributeSet();
	}
	return nullptr;
}

void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {

		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &APlayerCharacter::DoJumpStart);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &APlayerCharacter::DoJumpEnd);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &APlayerCharacter::Move);

		// Looking
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &APlayerCharacter::Look);

		EnhancedInputComponent->BindAction(PrimaryAction, ETriggerEvent::Triggered, this, &APlayerCharacter::Primary);
		EnhancedInputComponent->BindAction(SecondaryAction, ETriggerEvent::Started, this, &APlayerCharacter::Secondary);
		EnhancedInputComponent->BindAction(TertiaryAction, ETriggerEvent::Started, this, &APlayerCharacter::Tertiary);
	}
	else
	{
		UE_LOG(LogTemp, Error, TEXT("'%s' Failed to find an Enhanced Input component!..."), *GetNameSafe(this));
	}
}

void APlayerCharacter::Move(const FInputActionValue& Value)
{
	if (!GetIsAlive()) {return;}
	// input is a Vector2D
	FVector2D MovementVector = Value.Get<FVector2D>();

	// route the input
	DoMove(MovementVector.X, MovementVector.Y);
}

void APlayerCharacter::Look(const FInputActionValue& Value)
{
	if (!GetIsAlive()) {return;}
	// input is a Vector2D
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// route the input
	DoLook(LookAxisVector.X, LookAxisVector.Y);
}

void APlayerCharacter::Primary(const FInputActionValue& Value)
{
	ActivateAbility(GMTags::GMAbilities::Primary);

	//using hard coding is acceptable but easily cause error
	/*
	FGameplayTag PrimaryTag{
		FGameplayTag::RequestGameplayTag("GMTags.GMAbilities.Primary")
	};
	ActivateAbility(PrimaryTag);
	*/
}

void APlayerCharacter::Secondary(const FInputActionValue& Value)
{
	ActivateAbility(GMTags::GMAbilities::Secondary);
}

void APlayerCharacter::Tertiary(const FInputActionValue& Value)
{
	ActivateAbility(GMTags::GMAbilities::Tertiary);
}

void APlayerCharacter::ActivateAbility(const FGameplayTag& GameplayTag)
{
	if (!GetIsAlive()) {return;}
	if (!IsValid(GetAbilitySystemComponent())) { return; }
	GetAbilitySystemComponent()->TryActivateAbilitiesByTag(GameplayTag.GetSingleTagContainer());
}

void APlayerCharacter::DoMove(float Right, float Forward)
{
	if (GetController() != nullptr)
	{
		// find out which way is forward
		const FRotator Rotation = GetController()->GetControlRotation();
		const FRotator YawRotation(0, Rotation.Yaw, 0);

		// get forward vector
		const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

		// get right vector 
		const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

		// add movement 
		AddMovementInput(ForwardDirection, Forward);
		AddMovementInput(RightDirection, Right);
	}
}

void APlayerCharacter::DoLook(float Yaw, float Pitch)
{
	if (GetController() != nullptr)
	{
		// add yaw and pitch input to controller
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void APlayerCharacter::DoJumpStart()
{
	if (!GetIsAlive()) {return;}
	// signal the character to jump
	
	Jump();
}

void APlayerCharacter::DoJumpEnd()
{
	if (!GetIsAlive()) {return;}
	// signal the character to stop jumping
	StopJumping();
}