// practice


#include "Notifys/MeleeAttack.h"

#include "AbilitySystemComponent.h"
#include "KismetTraceUtils.h"
#include "Character/EnemyCharacter.h"
#include "Character/PlayerCharacter.h"
#include "GameplayTags/GMTags.h"

void UMeleeAttack::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime,
                              const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);
	FTransform SocketTransform{MeshComp->GetSocketTransform(SocketName)};
	
	FVector Start{SocketTransform.GetLocation()};
	FVector End{Start+SocketTransform.GetRotation().GetForwardVector().GetSafeNormal() *ExtensionOffset};
	
	TArray<FHitResult> Hits;
	
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(MeshComp->GetOwner());
	
	FCollisionResponseParams ResponseParams;
	ResponseParams.CollisionResponse.SetAllChannels(ECR_Ignore);
	ResponseParams.CollisionResponse.SetResponse(ECollisionChannel::ECC_Pawn,ECR_Overlap);
	
	
	UWorld* World = GEngine->GetWorldFromContextObject(MeshComp, EGetWorldErrorMode::LogAndReturnNull);
	if (!IsValid(World)) {return;}
	
	bool const bHit = World->SweepMultiByChannel(
		Hits, 
		Start, 
		End, 
		FQuat::Identity,
		ECC_Visibility, 
		FCollisionShape::MakeSphere(Radius), 
		QueryParams,
		ResponseParams
		);
	GEngine->AddOnScreenDebugMessage(-1,1.f,FColor::Green,FString::Printf(TEXT("Hit %d"),Hits.Num()));
	
	DrawDebugSphereTraceMulti(World,Start,End,Radius,EDrawDebugTrace::ForDuration,bHit,Hits,FColor::Red,FColor::Green,4.f);
	
	SendHitEventToActor(Hits,MeshComp);
}

void UMeleeAttack::SendHitEventToActor(TArray<FHitResult> Hits, const USkeletalMeshComponent* MeshComp)
{
	AEnemyCharacter* Enemy{Cast<AEnemyCharacter>(MeshComp->GetOwner())};
	if (!IsValid(Enemy)) {return;}
	
	for (const FHitResult& Hit: Hits)
	{
		APlayerCharacter* Player{Cast<APlayerCharacter>(Hit.GetActor())};
		if (!IsValid(Player)) {continue;}
		
		FGameplayEffectContextHandle ContextHandle{Enemy->GetAbilitySystemComponent()->
			MakeEffectContext()};
		ContextHandle.AddHitResult(Hit);
		
		FGameplayEventData Payload;
		Payload.Instigator=MeshComp->GetOwner();
		Payload.Target=Player;
		Payload.ContextHandle=ContextHandle;
		
		UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(Enemy,
			GMTags::Events::Enemy::MeleeAttackHit,Payload);
		
	}
}
