#include "Controllers/BaseHeroPlayerController.h"

void ABaseHeroPlayerController::RequestWorldTime_Internal()
{
	UE_LOG(LogTemp, Warning, TEXT("[Clock] Client sending request"));
	const auto World = GetWorld();
	check(World);

	ServerRequestWorldTime(World->GetTimeSeconds());
}

void ABaseHeroPlayerController::ServerRequestWorldTime_Implementation(double ClientTimestamp)
{
	UE_LOG(LogTemp, Warning, TEXT("[Clock] Server received request"));
	const auto World = GetWorld();
	check(World);

	ClientUpdateWorldTime(
		ClientTimestamp,
		World->GetTimeSeconds()
	);
}

void ABaseHeroPlayerController::ClientUpdateWorldTime_Implementation(double ClientTimestamp, double ServerTimestamp)
{
	const auto World = GetWorld();
	check(World);

	const auto RoundTripTime = World->GetTimeSeconds() - ClientTimestamp;
	UE_LOG(LogTemp, Warning, TEXT("[Clock] Client received reply, RTT=%.1fms"), RoundTripTime * 1000.0);

	RttCircularBuffer.Add(RoundTripTime);

	float AdjustedRtt = GetRoundTripTime();

	if (RttCircularBuffer.Num() == RttBufferMaxSize)
		RttCircularBuffer.RemoveAt(0);

	ServerWorldTimeDelta = ServerTimestamp - ClientTimestamp - AdjustedRtt / 2.0;
	bIsClockSynchronized = true;
}

ABaseHeroPlayerController::ABaseHeroPlayerController()
{
	NetworkClockUpdateFrequency = 1.0f;
	RttCircularBuffer = TArray<double>();
	RttCircularBuffer.Reserve(RttBufferMaxSize);
	bIsClockSynchronized = false;
}

void ABaseHeroPlayerController::PostNetInit()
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
		&ABaseHeroPlayerController::RequestWorldTime_Internal,
		NetworkClockUpdateFrequency,
		true
	);
}

double ABaseHeroPlayerController::GetServerWorldTimeDelta() const
{
	return ServerWorldTimeDelta;
}

double ABaseHeroPlayerController::GetServerWorldTime() const
{
	const auto World = GetWorld();
	check(World);

	return World->GetTimeSeconds() + GetServerWorldTimeDelta();
}

double ABaseHeroPlayerController::GetRoundTripTime() const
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

bool ABaseHeroPlayerController::IsClockSynchronized() const
{
	if (GetLocalRole() == ROLE_Authority)
		return true;

	return bIsClockSynchronized;
}
