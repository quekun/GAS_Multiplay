// practice


#include "Utils/GM_BlueprintFunctionLibrary.h"

#include "KismetTraceUtils.h"

#include "AbilitySystem/GM_AttributeSet.h"
#include "Kismet/GameplayStatics.h"
#include "Character/CharacterBase.h"
#include "Character/PlayerCharacter.h"
#include "Engine/OverlapResult.h"
#include "GameplayTags/GMTags.h"

EHitDirection UGM_BlueprintFunctionLibrary::GetHitDirection(const FVector& AvatarForward, const FVector& ToInstigator)
{
	const double Dot{ FVector::DotProduct(AvatarForward,ToInstigator) };
	if (Dot > 0.7f)
	{
		return EHitDirection::Forward;
	}
	else if (Dot < -0.7f)
	{
		return EHitDirection::Back;
	}
	
	FVector Cross{ FVector::CrossProduct(AvatarForward,ToInstigator) };
	return Cross.Z < 0.f ? EHitDirection::Left : EHitDirection::Right;
}

FName UGM_BlueprintFunctionLibrary::GetHitDirectionName(EHitDirection HitDirection)
{
	switch (HitDirection)
	{
	case EHitDirection::Left:
		return FName("Left");
	case EHitDirection::Right:
		return FName("Right");
	case EHitDirection::Forward:
		return FName("Forward");
	case EHitDirection::Back:
		return FName("Back");
	}
	return FName("None");
}

FClosestActorsWithTagResult UGM_BlueprintFunctionLibrary::FindClosestActorsWithTag(ACharacterBase* CharacterRef, FVector Origin, FName Tag,float SearchRange)
{
	if (!IsValid(CharacterRef)) {return FClosestActorsWithTagResult();}
	
	TArray<AActor*> ActorsWithTag;
	UGameplayStatics::GetAllActorsWithTag(CharacterRef, Tag, ActorsWithTag);
	
	AActor* ResultTarget{ nullptr };
	double ResultDist{ TNumericLimits<double>::Max() };

	for (auto& ResultActor : ActorsWithTag)
	{
		ACharacterBase* Character{ Cast<ACharacterBase>(ResultActor) };
		if(!IsValid(Character)) {continue;}

		double Distance{ FVector::Dist(Origin,Character->GetActorLocation()) };
		if (Distance >= ResultDist) { continue; }

		ResultDist = Distance;
		ResultTarget = ResultActor;
	}
	
	FClosestActorsWithTagResult Result;
	if (SearchRange>=ResultDist)
	{
		Result.Target = ResultTarget;
		Result.Dist = ResultDist;
	}
	return Result;
}

void UGM_BlueprintFunctionLibrary::SendDamageEventToPlayer(AActor* Target, FGameplayEventData& Payload, 
	const TSubclassOf<UGameplayEffect>& DamageEffect,const FGameplayTag& DataTag, float Damage,
	const FGameplayTag& EventTagOverride,UObject* OptionalParticleSystem)
{
	APlayerCharacter* Player{Cast<APlayerCharacter>(Target)};
	if (!IsValid(Player)) {return;}
	if (!Player->GetIsAlive()) {return;}

	FGameplayTag EventTag;
	if (!EventTagOverride.MatchesTagExact(GMTags::None))
	{
		EventTag=EventTagOverride;
	}
	else
	{
		UGM_AttributeSet* AttributeSet{Cast<UGM_AttributeSet>(Player->GetAttributeSet())};
		if (!IsValid(AttributeSet)) {return;}
	
		EventTag=AttributeSet->GetHealth()-Damage<=0.f?
			GMTags::Events::Player::Death:
			GMTags::Events::Player::HitReact;
	}
	
	Payload.OptionalObject=OptionalParticleSystem;
	UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(Player,EventTag,Payload);
	
	UGM_AbilitySystemComponent* ASC{ Cast<UGM_AbilitySystemComponent>(Player->GetAbilitySystemComponent())};
	if (!ASC) {return;}
	
	FGameplayEffectContextHandle ContextHandle{ASC->MakeEffectContext()};
	FGameplayEffectSpecHandle SpecHandle{
		ASC->MakeOutgoingSpec(
			DamageEffect,
			1.f,
			ContextHandle
		)
	};
	
	UAbilitySystemBlueprintLibrary::AssignTagSetByCallerMagnitude(SpecHandle,DataTag,-Damage);
	ASC->ApplyGameplayEffectSpecToSelf(*SpecHandle.Data.Get());
}

TArray<AActor*> UGM_BlueprintFunctionLibrary::HitBoxOverlapTest(AActor* AvatarActor,float Radius,
	float HitBoxForwardOffset,float HitBoxElevationOffset,bool bDrawDebug)
{
	if (!IsValid(AvatarActor)) { return TArray<AActor*>{};}
	TArray<AActor*> HitActors;
	
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(AvatarActor);

	FCollisionResponseParams ResponseParams;
	ResponseParams.CollisionResponse.SetAllChannels(ECR_Ignore);
	ResponseParams.CollisionResponse.SetResponse(ECC_Pawn, ECR_Block);

	FCollisionShape Sphere{ FCollisionShape::MakeSphere(Radius) };

	FVector SphereLocation{ AvatarActor->GetActorLocation() +
		AvatarActor->GetActorForwardVector() * HitBoxForwardOffset +
		FVector(0,0,HitBoxElevationOffset)
	};

	UWorld* World = GEngine->GetWorldFromContextObject(AvatarActor, EGetWorldErrorMode::LogAndReturnNull);
	if (!IsValid(World)) {return TArray<AActor*>{};}
	TArray<FOverlapResult> OutResults;
	World->OverlapMultiByChannel(
		OutResults,
		SphereLocation,
		FQuat::Identity,
		ECC_Visibility,
		Sphere,
		QueryParams,
		ResponseParams
	);

	for (const FOverlapResult& Result : OutResults)
	{
		ACharacterBase* CharacterBase{Cast<ACharacterBase>(Result.GetActor())};
		if (!IsValid(CharacterBase)) {continue;}
		if (!CharacterBase->GetIsAlive()) {continue;}
		
		HitActors.AddUnique(Result.GetActor());
	}

	if (bDrawDebug)
	{
		DrawHitBoxOverlapSphere(World,SphereLocation,Radius,OutResults);
	}
	return HitActors;
}

void UGM_BlueprintFunctionLibrary::DrawHitBoxOverlapSphere(const UWorld* World,const FVector& SphereLocation,
	float Radius,const TArray<FOverlapResult>& OutResults) 
{
	DrawDebugSphere(
		World,
		SphereLocation,
		Radius,
		16,
		FColor::White,
		false,
		3.f
	);

	for (const FOverlapResult& Result : OutResults)
	{
		AActor* Target{ Result.GetActor() };

		DrawDebugSphere(
			World,
			Target->GetActorLocation() + FVector(0, 0, 100.f),
			30.f,
			16,
			FColor::Red,
			false,
			3.f
		);
	}
}

void UGM_BlueprintFunctionLibrary::ApplyKnockBack(AActor* AvatarActor, TArray<AActor*> HitActors,
	float InnerRadius, float OuterRadius, float LaunchForceMagnitude, float RotationAngle, bool bDrawDebug)
{
	if (!IsValid(AvatarActor)) { return ;}
	for (AActor* HitActor : HitActors)
	{
		ACharacterBase* EnemyRef{ Cast<ACharacterBase>(HitActor) };
		if (!IsValid(EnemyRef)) {continue; }
		if (!EnemyRef->GetIsAlive()) {continue;}
		
		FVector AvatarLocation{ AvatarActor->GetActorLocation()};
		FVector HitLoaction{HitActor->GetActorLocation()};
		FVector ToHitActor{HitLoaction-AvatarLocation};
		const double Distance{ToHitActor.Length()};
		
		double LaunchForceValue{LaunchForceMagnitude};
		if (Distance > OuterRadius) {continue;}
		if (Distance >InnerRadius)
		{
			const FVector2D FalloffRange{InnerRadius,OuterRadius};
			const FVector2D LaunchForceRange{0,LaunchForceMagnitude};
			LaunchForceValue=FMath::GetMappedRangeValueClamped(FalloffRange,LaunchForceRange,Distance);;
		}
		
		ToHitActor.Z=0.f;
		ToHitActor=ToHitActor.GetSafeNormal();
		const FVector PitchAxis = FVector::CrossProduct(ToHitActor, FVector::UpVector).GetSafeNormal();
		const FVector LaunchDirection = ToHitActor.RotateAngleAxis(RotationAngle, PitchAxis);
		const FVector LaunchForce = LaunchDirection * LaunchForceValue;
		
		if (bDrawDebug)
		{
			UWorld* World = GEngine->GetWorldFromContextObject(AvatarActor, EGetWorldErrorMode::LogAndReturnNull);
			if (!IsValid(World)) {return ;}
			DrawDebugDirectionalArrow(World,AvatarLocation,HitLoaction+LaunchForce,100.f,FColor::Red,false);
		}
		EnemyRef->StopMovementUntilLand();
		EnemyRef->LaunchCharacter(LaunchForce,true,true);
	}
}




