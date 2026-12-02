#include "Network/ServerRewindableComponent.h"

#include "tp_8djv104_tp5.h"
#include "Components/ShapeComponent.h"

void UServerRewindableComponent::UpdateRewind()
{
	const auto Owner = GetOwner();
	check(Owner);

	const auto Shape = Owner->FindComponentByClass<UShapeComponent>();

	if (!Shape)
	{
		UE_LOGF(
			LogRewind,
			Warning,
			"Actor '%ls' has no instance of '%ls'.",
			*Owner->GetName(),
			*UShapeComponent::StaticClass()->GetName()
		)
		return;
	}

	const auto Data = FRewindCollider::Get(*Shape);

	Buffer.Add(Data);
}

UServerRewindableComponent::UServerRewindableComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	MaxRewindTime = 0.5f;

	UpdateTimerHandle = FTimerHandle();
}

void UServerRewindableComponent::BeginPlay()
{
	Super::BeginPlay();

	const auto Owner = GetOwner();

	if (!Owner || !Owner->HasAuthority())
		return;

	const auto World = GetWorld();
	check(World);

	auto& TimerManager = World->GetTimerManager();

	TimerManager.SetTimer(
		UpdateTimerHandle,
		this,
		&UServerRewindableComponent::UpdateRewind,
		RewindUpdateFrequency,
		true
	);

	check(MaxRewindTime > 0);
	const auto Capacity = FMath::CeilToInt(MaxRewindTime / RewindUpdateFrequency);

	Buffer = TCircularHistoryBuffer<FRewindCollider>(Capacity);
}

bool UServerRewindableComponent::Query(double Timestamp, TFunctionRef<void()> Test)
void UServerRewindableComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	const auto World = GetWorld();

	if (World)
	{
		auto& TimerManager = World->GetTimerManager();
		TimerManager.ClearTimer(UpdateTimerHandle);
	}

	Super::EndPlay(EndPlayReason);
}

{
	
}
