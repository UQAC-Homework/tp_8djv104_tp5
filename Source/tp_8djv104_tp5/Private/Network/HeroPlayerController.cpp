#include "Network/HeroPlayerController.h"

void AHeroPlayerController::RequestWorldTime_Internal()
{
	const auto World = GetWorld();
	check(World);

	ServerRequestWorldTime(World->GetTimeSeconds());
}

void AHeroPlayerController::ServerRequestWorldTime_Implementation(double ClientTimestamp)
{
	const auto World = GetWorld();
	check(World);

	ClientUpdateWorldTime_Implementation(
		ClientTimestamp,
		World->GetTimeSeconds()
	);
}

void AHeroPlayerController::ClientUpdateWorldTime_Implementation(double ClientTimestamp, double ServerTimestamp)
{
	const auto World = GetWorld();
	check(World);

	const auto RoundTripTime = World->GetTimeSeconds() - ClientTimestamp;

	RttCircularBuffer.Add(RoundTripTime);

	float AdjustedRtt = GetRoundTripTime();

	if (RttCircularBuffer.Num() == RttBufferMaxSize)
		RttCircularBuffer.RemoveAt(0);

	ServerWorldTimeDelta = ServerTimestamp - ClientTimestamp - AdjustedRtt / 2.0f;
}

AHeroPlayerController::AHeroPlayerController()
{
	NetworkClockUpdateFrequency = 1.0f;
	RttCircularBuffer = TArray<float>();
	RttCircularBuffer.Reserve(RttBufferMaxSize);
}

void AHeroPlayerController::PostNetInit()
{
	Super::PostNetInit();

	if (GetLocalRole() == ROLE_Authority)
		return;

	RequestWorldTime_Internal();

	if (NetworkClockUpdateFrequency <= 0.0f)
		return;

	const auto World = GetWorld();
	check(World);

	auto& TimeManager = World->GetTimerManager();

	FTimerHandle TimerHandle;
	TimeManager.SetTimer(
		TimerHandle,
		this,
		&AHeroPlayerController::RequestWorldTime_Internal,
		NetworkClockUpdateFrequency,
		true
	);
}

double AHeroPlayerController::GetServerWorldTimeDelta() const
{
	return ServerWorldTimeDelta;
}

double AHeroPlayerController::GetServerWorldTime() const
{
	const auto World = GetWorld();
	check(World);

	return World->GetTimeSeconds() + ServerWorldTimeDelta;
}

double AHeroPlayerController::GetRoundTripTime() const
{
	const auto Count = RttCircularBuffer.Num();

	if (Count == 0)
		return 0;

	if (RttCircularBuffer.Num() < RttBufferMaxSize)
		return RttCircularBuffer[Count - 1];

	float AdjustedRtt = 0;

	auto Tmp = RttCircularBuffer;
	Tmp.Sort();

	for (auto i = 1; i < RttBufferMaxSize - 1; i++)
		AdjustedRtt += Tmp[i];

	AdjustedRtt /= RttBufferMaxSize - 2;

	return AdjustedRtt;
}

bool AHeroPlayerController::IsClockSynchronized() const
{
	return true;
}
