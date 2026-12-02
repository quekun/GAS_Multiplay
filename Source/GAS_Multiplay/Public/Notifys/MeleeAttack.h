// practice

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "MeleeAttack.generated.h"

/**
 * 
 */
UCLASS()
class GAS_MULTIPLAY_API UMeleeAttack : public UAnimNotifyState
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere)
	FName SocketName;
	
	UPROPERTY(EditAnywhere)
	float ExtensionOffset{40.f};
	
	UPROPERTY(EditAnywhere)
	float Radius{100.f};
	
public:
	virtual void NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference) override;

private:
	void SendHitEventToActor(TArray<FHitResult> Hits, const USkeletalMeshComponent* MeshComp);
};
