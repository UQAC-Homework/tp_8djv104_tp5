#include "Network/RewindCollider.h"

#include "tp_8djv104_tp5.h"
#include "Components/CapsuleComponent.h"

FRewindCollider FRewindCollider::Get(const UShapeComponent& Shape)
{
	const auto World = Shape.GetWorld();
	check(World);

	const auto Timestamp = World->GetTimeSeconds();
	const auto Location = Shape.GetComponentLocation();
	const auto Rotation = Shape.GetComponentRotation().Quaternion();

	return FRewindCollider(Timestamp, Location, Rotation);
}

void FRewindCollider::Set(UShapeComponent& Shape, const FRewindCollider& Data)
{
	Shape.SetWorldLocationAndRotation(
		Data.Location,
		Data.Rotation,
		false,
		nullptr,
		ETeleportType::TeleportPhysics
	);
}

FRewindCollider FRewindCollider::Interpolate(const FRewindCollider& A, const FRewindCollider& B, float Timestamp)
{
	const double Span = B.Timestamp - A.Timestamp;

	if (Span <= KINDA_SMALL_NUMBER)
		return A;

	const double Alpha = FMath::Clamp((Timestamp - A.Timestamp) / Span, 0.0, 1.0);

	const auto Location = FMath::Lerp(A.Location, B.Location, Alpha);
	const auto Rotation = FQuat::Slerp(A.Rotation, B.Rotation, Alpha);

	return FRewindCollider(Timestamp, Location, Rotation);
}

void FRewindCollider::DrawDebug(const UShapeComponent* Shape, FColor Color) const
{
	if (!Shape)
	{
		UE_LOG(
			LogRewind,
			Warning,
			TEXT("Tried to draw a debug shape, but no shape was provided.")
		);
		return;
	}

	const auto World = Shape->GetWorld();
	check(World);

	const auto Capsule = Cast<UCapsuleComponent>(Shape);

	if (Capsule)
	{
		DrawDebugCapsule(
			World,
			Location,
			Capsule->GetScaledCapsuleHalfHeight(),
			Capsule->GetScaledCapsuleRadius(),
			Rotation,
			Color
		);
	}
}
