#include "Network/ServerRewindableComponent.h"

#include "tp_8djv104_tp5.h"
#include "Components/ShapeComponent.h"

void UServerRewindableComponent::UpdateRewind()
{
	const auto Shape = GetShape();

	if (!Shape)
		return;

	const auto Data = FRewindCollider::Get(*Shape);

	Buffer.Add(Data);
}

UShapeComponent* UServerRewindableComponent::GetShape() const
{
	auto Shape = ShapeComponent.Get();

	if (Shape)
		return Shape;

	const auto Owner = GetOwner();
	check(Owner);

	Shape = Owner->FindComponentByClass<UShapeComponent>();

	if (!Shape)
	{
		UE_LOGF(
			LogRewind,
			Warning,
			"Actor '%ls' has no instance of '%ls'.",
			*Owner->GetName(),
			*UShapeComponent::StaticClass()->GetName()
		)
		return nullptr;
	}

	ShapeComponent = Shape;
	return Shape;
}

bool UServerRewindableComponent::FindFramingSamples(
	const double Timestamp,
	FRewindCollider& OutPre,
	FRewindCollider& OutPost
) const
{
	const auto Count = Buffer.Num();

	if (Count == 0)
		return false;

	for (auto i = 0; i < Count; ++i)
	{
		const auto& Current = Buffer[i];

		if (Current.Timestamp > Timestamp)
			continue;

		OutPre = Current;

		if (i > 0)
			OutPost = Buffer[i - 1];
		else
			OutPost = Current;

		return true;
	}

	OutPre = Buffer[Count - 1];
	OutPost = Buffer[Count - 1];
	return true;
}

UServerRewindableComponent::UServerRewindableComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	MaxRewindTime = 0.5f;
	bDrawRewindDebug = true;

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

bool UServerRewindableComponent::IsWithinRange(const double Timestamp) const
{
	if (Buffer.Num() == 0)
		return false;

	const auto& Latest = Buffer[0];

	// Too in Future
	if (Timestamp > Latest.Timestamp)
		return false;

	const auto Oldest = Buffer[Buffer.Num() - 1];

	// Too in Past
	if (Timestamp < Oldest.Timestamp)
		return false;

	return true;
}

bool UServerRewindableComponent::Query(const double Timestamp, const TFunctionRef<bool(UShapeComponent&)>& Test) const
{
	const auto Owner = GetOwner();

	if (!Owner || !Owner->HasAuthority())
		return false;

	const auto Shape = GetShape();

	if (!Shape)
		return false;

	auto PreSample = FRewindCollider();
	auto PostSample = FRewindCollider();

	if (!FindFramingSamples(Timestamp, PreSample, PostSample))
		return false;

	const auto Sample = FRewindCollider::Interpolate(PreSample, PostSample, Timestamp);

	const auto CurrentSample = FRewindCollider::Get(*Shape);

	FRewindCollider::Set(*Shape, Sample);

	const auto Success = Test.operator()(*Shape);

	FRewindCollider::Set(*Shape, CurrentSample);

	if (bDrawRewindDebug)
	{
		CurrentSample.DrawDebug(Shape, FColor::Red);
		Sample.DrawDebug(Shape, FColor::Green);
	}

	return Success;
}
