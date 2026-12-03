#pragma once

#include "CoreMinimal.h"
#include "InputActionValue.h"
#include "GameFramework/Character.h"
#include "HeroCharacterBase.generated.h"

/// Class that represents the base for any hero character
UCLASS()
class TP_8DJV104_TP5_API AHeroCharacterBase : public ACharacter
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, Category=Rewind)
	bool bEnableRewind;
	
	// NOTE: Due to the hero being able to be an AI, it is important to give the start and end,
	// instead of the start and direction

	UFUNCTION(Server, Reliable)
	void Server_ConfirmShot(const FVector& Start, const FVector& End, const AActor* HitActor, const double Timestamp);

	/// Processes the given hit from a fire action
	void ProcessFireHit(const FVector& Start, const FVector& End, const AActor* HitActor, const double Timestamp);

public:
	AHeroCharacterBase();

	/** Handles move inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoMove(float Right, float Forward);

	/** Handles look inputs from either controls or UI interfaces */
	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoLook(float Yaw, float Pitch);

	UFUNCTION(BlueprintCallable, Category="Input")
	virtual void DoFire(FVector StartLocation, FVector EndLocation);
};
