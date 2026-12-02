#pragma once

#include "Components/ShapeComponent.h"
#include "RewindCollider.generated.h"

/// Structure holding the information about a collider in time
USTRUCT(BlueprintType)
struct FRewindCollider
{
	GENERATED_BODY()

	/// Time in seconds since the start of the game
	double Timestamp;

	/// Location of the collider at the instant
	FVector Location;

	/// Rotation of the collider at the instant
	FQuat<FRotator::FReal> Rotation;

public:
	/// Gets the information of the given shape
	static FRewindCollider Get(const UShapeComponent& Shape);
};
