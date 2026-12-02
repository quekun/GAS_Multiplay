// practice

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "GM_PlayerController.generated.h"

/**
 * 
 */
class UInputMappingContext;

UCLASS()
class GAS_MULTIPLAY_API AGM_PlayerController : public APlayerController
{
	GENERATED_BODY()
	
private:
	UPROPERTY(EditAnywhere, Category = "GM|Input")
	TArray<TObjectPtr<UInputMappingContext>> InputMappingContexts;

	/** Input mapping context setup */
	virtual void SetupInputComponent() override;
};
