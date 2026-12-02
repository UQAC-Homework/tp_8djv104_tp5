#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "LobbyGameState.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlayerJoined, const APlayerState*, PlayerState);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlayerLeft, const APlayerState*, PlayerState);

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnCountdown, const bool, IsSynchronized, const double, TimeRemaining);

UCLASS()
class TP_8DJV104_TP5_API ALobbyGameState : public AGameStateBase
{
	GENERATED_BODY()

	UPROPERTY(Replicated, ReplicatedUsing=OnRep_CountdownEndTime)
	double CountdownEndTime;

	FTimerHandle CountdownUpdateTimer;

	UFUNCTION()
	void OnRep_CountdownEndTime();

	void CountdownUpdate() const;

protected:
	/// Called when a player joins the lobby
	UPROPERTY(BlueprintAssignable, Category=Player)
	FOnPlayerJoined OnPlayerJoined;

	/// Called when a player leaves the lobby
	UPROPERTY(BlueprintAssignable, Category=Player)
	FOnPlayerLeft OnPlayerLeft;

	/// Called when the countdown is updated
	UPROPERTY(BlueprintAssignable, Category=Time)
	FOnCountdown OnCountdown;

public:
	virtual void AddPlayerState(APlayerState* PlayerState) override;
	virtual void RemovePlayerState(APlayerState* PlayerState) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	/// Starts a countdown with the given duration
	void StartCountdown(double Duration);
};
