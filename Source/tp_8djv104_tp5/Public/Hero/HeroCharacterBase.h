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

protected:
	/// Called when this hero hits another actor
	virtual void OnFireHit(AActor* Actor);
};
