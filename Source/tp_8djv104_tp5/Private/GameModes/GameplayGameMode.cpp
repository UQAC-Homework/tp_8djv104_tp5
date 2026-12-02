#include "GameModes/GameplayGameMode.h"

#include "Hero/HeroLibrary.h"
#include "PlayerStates/BaseHeroPlayerState.h"

UClass* AGameplayGameMode::GetDefaultPawnClassForController_Implementation(AController* InController)
{
	if (!HeroesTable)
		return Super::GetDefaultPawnClassForController_Implementation(InController);

	const auto PlayerState = InController->GetPlayerState<ABaseHeroPlayerState>();

	if (!PlayerState)
		return Super::GetDefaultPawnClassForController_Implementation(InController);

	const auto HeroTag = PlayerState->GetHeroTag();

	FHeroRowData Row;

	if (!UHeroLibrary::FindHeroRowByTag(HeroesTable, HeroTag, Row))
	{
		if (!UHeroLibrary::GetDefaultHero(HeroesTable, Row))
			return Super::GetDefaultPawnClassForController_Implementation(InController);
	}

	const auto Data = Row.Data;

	if (!Data)
		return Super::GetDefaultPawnClassForController_Implementation(InController);

	return Data->PawnClass;
}
