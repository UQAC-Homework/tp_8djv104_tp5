#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "GameFramework/GameModeBase.h"
#include "LobbyGameMode.generated.h"

UCLASS()
class TP_8DJV104_TP5_API ALobbyGameMode : public AGameModeBase
{
	GENERATED_BODY()

	/// Defines if a countdown has been started
	bool HasStartedCountdown;

	/// Duration of the countdown in seconds
	UPROPERTY(EditDefaultsOnly, Category=Game, meta=(ClampMin=5))
	double CountdownDuration;

	UPROPERTY(EditDefaultsOnly, Category=Hero)
	TObjectPtr<UDataTable> HeroesTable;

	UPROPERTY(Transient)
	FGameplayTagContainer AllowedHeroes;

	/// Minimum amount of players before starting the game
	UPROPERTY(EditAnywhere, Category=Game, meta=(ClampMin=1))
	int MinimumPlayerCount;

	/// Level to use as the game
	UPROPERTY(EditDefaultsOnly, Category=Game)
	TSoftObjectPtr<UWorld> GameLevel;

public:
	ALobbyGameMode();
	virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;

	/// Checks if the hero with the given tag is allowed
	bool IsHeroAllowed(const FGameplayTag Tag) const;

	/// Attempts to start the game
	void TryStartGame();

protected:
	/// Checks if a game is ready to be started
	virtual bool CanStartGame();

	/// Triggers the game to start
	virtual void StartGame() const;

	/// Attempts to start the countdown
	virtual void TryStartCountdown();
};
