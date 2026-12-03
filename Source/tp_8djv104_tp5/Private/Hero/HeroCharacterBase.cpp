#include "Hero/HeroCharacterBase.h"

#include "tp_8djv104_tp5.h"
#include "Controllers/BaseHeroPlayerController.h"
#include "Network/ServerRewindableComponent.h"

void AHeroCharacterBase::Server_ConfirmShot_Implementation(
	const FVector& Start,
	const FVector& End,
	const AActor* HitActor,
	const double Timestamp
)
{
	ProcessFireHit(Start, End, HitActor, Timestamp);
}

void AHeroCharacterBase::ProcessFireHit(
	const FVector& Start,
	const FVector& End,
	const AActor* HitActor,
	const double Timestamp
)
{
	// Server-only
	if (!HasAuthority())
	{
		Server_ConfirmShot(Start, End, HitActor, Timestamp);
		return;
	}

	if (!HitActor)
	{
		UE_LOG(
			LogHit,
			Warning,
			TEXT("Target actor was not found.")
		);
		return;
	}

	// Is origin position legit?
	const auto CurrentLocation = GetActorLocation();
	
	if (FVector::Distance(CurrentLocation, Start) > 500)
	{
		UE_LOG(
			LogHit,
			Warning,
			TEXT("Source is too far from given start.")
		);
		return;
	}

	auto bWasHit = false;
	const auto Test = [this, Start, End, HitActor]()
	{
		const auto World = GetWorld();
		check(World);

		FHitResult Hit;

		FCollisionQueryParams Params = FCollisionQueryParams(
			FName(TEXT("FireTrace")),
			true,
			this
		);

		bool bHit = World->LineTraceSingleByChannel(
			Hit,
			Start,
			End,
			ECC_WorldDynamic,
			Params
		);

		if (!bHit || !Hit.bBlockingHit)
			return false;

		const auto Actor = Hit.GetActor();

		if (Actor != HitActor)
			return false;

		return true;
	};

	if (bEnableRewind)
	{
		const auto Rewind = HitActor->FindComponentByClass<UServerRewindableComponent>();

		if (!Rewind)
		{
			UE_LOGF(
				LogHit,
				Warning,
				"Could not find the component '%ls' on the actor '%ls'.",
				*UServerRewindableComponent::StaticClass()->GetName(),
				*HitActor->GetName()
			);
			return;
		}

		// Was the shot from the future?
		if (!Rewind->IsWithinRange(Timestamp))
		{
			UE_LOG(
				LogHit,
				Display,
				TEXT("Hit was triggered outside of the available rewind range.")
			);
			return;
		}

		// Was truly a hit?
		bWasHit = Rewind->Query(Timestamp, [Test](auto& Shape)
		{
			return Test.operator()();
		});
	}
	else
		bWasHit = Test.operator()();

	if (!bWasHit)
	{
		UE_LOGF(
			LogHit,
			Display,
			"Hit from '%ls' at '%f' did not hit '%ls'.",
			*Start.ToString(),
			Timestamp,
			*HitActor->GetName()
		);
		return;
	}

	if (GEngine)
	{
		const auto World = GetWorld();
		check(World);

		GEngine->AddOnScreenDebugMessage(
			-1,
			1,
			FColor::Green,
			FString::Printf(
				TEXT("Hit was confirmed from '%f' milliseconds ago."),
				World->GetTimeSeconds() - Timestamp
			)
		);
	}
}

AHeroCharacterBase::AHeroCharacterBase()
{
	PrimaryActorTick.bCanEverTick = true;
	bEnableRewind = true;

	const auto Rewind = CreateDefaultSubobject<UServerRewindableComponent>(TEXT("Rewind"));
}

void AHeroCharacterBase::DoMove(const float Right, const float Forward)
{
	const auto Controller = GetController();

	if (!Controller)
		return;

	// find out which way is forward
	const FRotator Rotation = Controller->GetControlRotation();
	const FRotator YawRotation(0, Rotation.Yaw, 0);

	// get forward vector
	const FVector ForwardDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);

	// get right vector 
	const FVector RightDirection = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	// add movement 
	AddMovementInput(ForwardDirection, Forward);
	AddMovementInput(RightDirection, Right);
}

void AHeroCharacterBase::DoLook(const float Yaw, const float Pitch)
{
	const auto Controller = GetController();

	if (!Controller)
		return;

	// add yaw and pitch input to controller
	AddControllerYawInput(Yaw);
	AddControllerPitchInput(Pitch);
}

void AHeroCharacterBase::DoFire(const FVector StartLocation, const FVector EndLocation)
{
	const auto World = GetWorld();
	check(World);

	FHitResult Hit;

	FCollisionQueryParams Params = FCollisionQueryParams(
		FName(TEXT("FireTrace")),
		true,
		this
	);

	DrawDebugLine(
		World,
		StartLocation,
		EndLocation,
		FColor::Green,
		false,
		1,
		0,
		5
	);

	bool bHit = World->LineTraceSingleByChannel(
		Hit,
		StartLocation,
		EndLocation,
		ECC_WorldDynamic,
		Params
	);

	if (!bHit || !Hit.bBlockingHit)
		return;

	const auto Actor = Hit.GetActor();

	if (!Actor)
		return;

	const auto Rewind = Actor->FindComponentByClass<UServerRewindableComponent>();

	if (!Rewind)
		return;

	const auto Controller = GetController<ABaseHeroPlayerController>();

	if (!Controller)
		return;

	const auto ShotTime = Controller->GetServerWorldTime() - Controller->GetRoundTripTime() / 2;

	ProcessFireHit(StartLocation, EndLocation, Actor, ShotTime);
}
