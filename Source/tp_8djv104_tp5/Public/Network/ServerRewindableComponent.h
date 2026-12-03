#pragma once

#include "CoreMinimal.h"
#include "MotionDelayBuffer.h"
#include "RewindCollider.h"
#include "Components/ActorComponent.h"
#include "ServerRewindableComponent.generated.h"

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class TP_8DJV104_TP5_API UServerRewindableComponent : public UActorComponent
{
	GENERATED_BODY()

	/// Frequency in seconds at which the rewind is updated
	static constexpr float RewindUpdateFrequency = 1.0f / 60.0f;

	TCircularHistoryBuffer<FRewindCollider> Buffer;

	FTimerHandle UpdateTimerHandle;

	mutable TWeakObjectPtr<UShapeComponent> ShapeComponent;

	/// Maximum amount of seconds the rewind information is stored
	UPROPERTY(EditDefaultsOnly, Category=Rewind, meta=(ClampMin=0.1f))
	double MaxRewindTime;

	/// Defines if the component draws the rewind debugging shapes
	UPROPERTY(EditDefaultsOnly, Category=Rewind)
	bool bDrawRewindDebug;

	void UpdateRewind();

	/// Gets the shape component targeted
	UShapeComponent* GetShape() const;

	/// Gets the  frames from the given timestamp
	bool FindFramingSamples(const double Timestamp, FRewindCollider& OutPre, FRewindCollider& OutPost) const;

public:
	UServerRewindableComponent();
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	/// Checks if the given timestamp is within the range of the recorded history
	bool IsWithinRange(const double Timestamp) const;

	/// Queries the given test at the given timestamp
	bool Query(const double Timestamp, const TFunctionRef<bool(UShapeComponent&)>& Test) const;
};
