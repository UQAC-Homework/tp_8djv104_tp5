#include "GameStates/LobbyGameState.h"

#include "Controllers/BaseHeroPlayerController.h"
#include "Net/UnrealNetwork.h"

void ALobbyGameState::OnRep_CountdownEndTime()
{
	CountdownUpdateTimer.Invalidate();

	const auto World = GetWorld();
	check(World);

	auto& TimeManager = World->GetTimerManager();
	TimeManager.SetTimer(
		CountdownUpdateTimer,
		this,
		&ALobbyGameState::CountdownUpdate,
		0.1f,
		true
	);
}

void ALobbyGameState::CountdownUpdate() const
{
	if (!OnCountdown.IsBound())
		return;

	const auto World = GetWorld();
	check(World);

	const auto LocalPlayer = World->GetFirstLocalPlayerFromController();
	check(LocalPlayer);

	if (!LocalPlayer)
	{
		UE_LOGF(
			LogController,
			Error,
			"Failed to find a local player in '%ls'.",
			*GetNameSafe(World)
		);
		return;
	}

	const auto Controller = LocalPlayer->GetPlayerController(World);
	check(Controller);

	const auto HeroController = Cast<ABaseHeroPlayerController>(Controller);

	if (!HeroController || !HeroController->IsClockSynchronized())
	{
		OnCountdown.Broadcast(false, 0.0);
		return;
	}

	const auto TimeRemaining = CountdownEndTime - HeroController->GetServerWorldTime();

	OnCountdown.Broadcast(true, TimeRemaining);
}

void ALobbyGameState::AddPlayerState(APlayerState* PlayerState)
{
	Super::AddPlayerState(PlayerState);

	if (OnPlayerJoined.IsBound())
		OnPlayerJoined.Broadcast(PlayerState);
}

void ALobbyGameState::RemovePlayerState(APlayerState* PlayerState)
{
	if (OnPlayerLeft.IsBound())
		OnPlayerLeft.Broadcast(PlayerState);

	Super::RemovePlayerState(PlayerState);
}

void ALobbyGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(ALobbyGameState, CountdownEndTime);
}

void ALobbyGameState::StartCountdown(double Duration)
{
	if (!HasAuthority())
		return;

	if (Duration <= 0)
	{
		UE_LOG(
			LogTemp,
			Error,
			TEXT("Countdown must have a duration larger than 0.")
		);
		return;
	}

	const auto World = GetWorld();
	check(World);

	CountdownEndTime = World->GetTimeSeconds() + Duration;

	if (GetNetMode() == NM_ListenServer)
		OnRep_CountdownEndTime();
}
