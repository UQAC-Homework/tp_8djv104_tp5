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
	FQuat Rotation;

public:
	/// Gets the information of the given shape
	static FRewindCollider Get(const UShapeComponent& Shape);

	/// Sets the information of the given shape to the ones from the given data
	static void Set(UShapeComponent& Shape, const FRewindCollider& Data);

	/// Interpolates between the given instances for the given timestamp
	static FRewindCollider Interpolate(const FRewindCollider& A, const FRewindCollider& B, float Timestamp);

	/// Draws a debug shape of the given color
	void DrawDebug(const UShapeComponent* Shape, FColor Color) const;
};
