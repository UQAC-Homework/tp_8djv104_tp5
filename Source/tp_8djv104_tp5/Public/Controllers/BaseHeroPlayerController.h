#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "BaseHeroPlayerController.generated.h"

/// Player controller handling all behaviors of the player hero
UCLASS()
class TP_8DJV104_TP5_API ABaseHeroPlayerController : public APlayerController
{
	GENERATED_BODY()

	/// Maximum amount of items the RTT buffer will keep
	static constexpr TArray<float>::SizeType RttBufferMaxSize = 10;

	double ServerWorldTimeDelta = 0.0f;
	TArray<double> RttCircularBuffer;
	bool bIsClockSynchronized;

	/// Requests an update on the world time to the server
	void RequestWorldTime_Internal();

	UFUNCTION(Server, Unreliable)
	void ServerRequestWorldTime(double ClientTimestamp);

	UFUNCTION(Client, Unreliable)
	void ClientUpdateWorldTime(double ClientTimestamp, double ServerTimestamp);

public:
	ABaseHeroPlayerController();
	virtual void PostNetInit() override;

	/// Gets the delta of world times between the server and the client
	UFUNCTION(BlueprintPure)
	double GetServerWorldTimeDelta() const;

	/// Gets the estimated world time of the server
	UFUNCTION(BlueprintPure)
	double GetServerWorldTime() const;

	/// Gets the current round trip time
	UFUNCTION(BlueprintPure)
	double GetRoundTripTime() const;

	/// Checks if the client's clock is synchronized with the server's
	UFUNCTION(BlueprintPure)
	bool IsClockSynchronized() const;

protected:
	/// Frequency at which the network clock will try to be updated
	UPROPERTY(EditDefaultsOnly, Category=GameState)
	float NetworkClockUpdateFrequency;
};
