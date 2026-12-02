#include "Hero/HeroCharacterBase.h"

#include "Controllers/BaseHeroPlayerController.h"
#include "Network/ServerRewindableComponent.h"

AHeroCharacterBase::AHeroCharacterBase()
{
	PrimaryActorTick.bCanEverTick = true;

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

	OnFireHit(Actor);
}

void AHeroCharacterBase::OnFireHit(AActor* Actor)
{
	if (!Actor)
		return;

	const auto Rewind = Actor->FindComponentByClass<UServerRewindableComponent>();

	if (!Rewind)
		return;

	const auto Controller = GetController<ABaseHeroPlayerController>();

	if (!Controller)
		return;

	const auto ShotTime = Controller->GetServerWorldTime() - Controller->GetRoundTripTime() / 2;

	GEngine->AddOnScreenDebugMessage(
		-1,
		1.f,
		FColor::Green,
		FString::Printf(
			TEXT("Hit: %s at %f"),
			*Actor->GetName(),
			ShotTime
		)
	);
}
