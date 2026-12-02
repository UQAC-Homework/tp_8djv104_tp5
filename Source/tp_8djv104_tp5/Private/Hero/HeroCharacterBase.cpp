#include "Hero/HeroCharacterBase.h"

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
