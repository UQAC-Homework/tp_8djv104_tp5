#include "Network/RewindCollider.h"

FRewindCollider FRewindCollider::Get(const UShapeComponent& Shape)
{
	const auto Location = Shape.GetComponentLocation();
	const auto Rotation = Shape.GetComponentRotation().Quaternion();

	return FRewindCollider(0, Location, Rotation);
}
