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

	/// Maximum amount of seconds the rewind information is stored
	UPROPERTY(EditAnywhere, Category=Rewind, meta=(ClampMin=0.1f))
	double MaxRewindTime;

	void UpdateRewind();

public:
	UServerRewindableComponent();
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	/// Queries the given test at the given timestamp
	bool Query(double Timestamp, TFunctionRef<void ()> Test);
};
