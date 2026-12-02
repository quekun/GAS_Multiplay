// practice

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "GM_BlueprintFunctionLibrary.generated.h"

class UGameplayEffect;
struct FGameplayEventData;
struct FGameplayTag;
/**
 * 
 */
USTRUCT(BlueprintType)
struct FClosestActorsWithTagResult
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite)
	TWeakObjectPtr<AActor> Target;

	UPROPERTY(BlueprintReadWrite)
	float Dist{ 0.f };
}; 


UENUM(BlueprintType)
enum class EHitDirection : uint8
{
	Left,
	Right,
	Forward,
	Back
};


UCLASS()
class GAS_MULTIPLAY_API UGM_BlueprintFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintPure)
	static EHitDirection GetHitDirection(const FVector& AvatarForward, const FVector& ToInstigator);

	UFUNCTION(BlueprintPure)
	static FName GetHitDirectionName(EHitDirection HitDirection);

	UFUNCTION(BlueprintCallable)
	static FClosestActorsWithTagResult FindClosestActorsWithTag(ACharacterBase* CharacterRef, FVector Origin, FName Tag,float SearchRange);
	
	UFUNCTION(BlueprintCallable)
	static void SendDamageEventToPlayer(AActor* Target,UPARAM(ref) FGameplayEventData& Payload,const TSubclassOf<UGameplayEffect>& DamageEffect,const FGameplayTag& DataTag,float Damage,const FGameplayTag& EventTagOverride,UObject* OptionalParticleSystem=nullptr);
	
	UFUNCTION(BlueprintCallable)
	static TArray<AActor*> HitBoxOverlapTest(AActor* AvatarActor,float Radius,
		float HitBoxForwardOffset=0.f,float HitBoxElevationOffset=0.f,bool bDrawDebug=false);
	
	static void DrawHitBoxOverlapSphere(const UWorld* World,const FVector& SphereLocation, float Radius,const TArray<FOverlapResult>& OutResults) ;
	
	UFUNCTION(BlueprintCallable)
	static void ApplyKnockBack(AActor* AvatarActor,TArray<AActor*> HitActors,float InnerRadius,
		float OuterRadius,float LaunchForceMagnitude,float RotationAngle,bool bDrawDebug);
};
