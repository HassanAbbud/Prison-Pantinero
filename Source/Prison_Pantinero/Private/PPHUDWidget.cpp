// PPHUDWidget.cpp
#include "PPHUDWidget.h"
#include "PickupBase.h"
#include "PrisonPatinteroGameState.h"
#include "PPCharacterBase.h"
#include "WardenCharacter.h"
#include "PrisonerCharacter.h"
#include "Kismet/GameplayStatics.h"

void UPPHUDWidget::NativeTick(const FGeometry& MyGeometry, float InDeltaTime)
{
	Super::NativeTick(MyGeometry, InDeltaTime);

	// Read from replicated GameState
	APrisonPatinteroGameState* GS = Cast<APrisonPatinteroGameState>(
		GetWorld()->GetGameState());

	if (GS)
	{
		DisplayTimeRemaining = GS->TimeRemaining;
		DisplayCountdown = GS->CountdownTime;
		DisplayPrisonersEscaped = GS->PrisonersEscaped;
		DisplayWardenScore = GS->WardenScore;

		switch (GS->RoundState)
		{
		case ERoundState::WaitingForPlayers:
			DisplayRoundState = TEXT("Waiting for Players...Press T to start");
			DisplayResultMessage = TEXT("");
			break;
		case ERoundState::Countdown:
			DisplayRoundState = FString::Printf(TEXT("Starting in %d..."), GS->CountdownTime);
			DisplayResultMessage = TEXT("");
			break;
		case ERoundState::RoundActive:
			DisplayRoundState = TEXT("ROUND ACTIVE");
			DisplayResultMessage = TEXT("");
			break;
		case ERoundState::RoundOver:
			DisplayRoundState = TEXT("ROUND OVER");
			DisplayResultMessage = GS->bPrisonersWon
				? TEXT("PRISONERS ESCAPED!")
				: TEXT("WARDEN HOLDS THE LINE!");
			break;
		}
	}

	// Read from local pawn
	APlayerController* PC = GetOwningPlayer();
	if (!PC) return;

	APPCharacterBase* MyChar = Cast<APPCharacterBase>(PC->GetPawn());
	if (MyChar)
	{
		DisplayStamina = MyChar->Stamina;
		DisplayMyScore = MyChar->Score;
		DisplayHasPickup = MyChar->bHasPickup;

		if (MyChar->bHasPickup && MyChar->HeldPickupClass)
		{
			APickupBase* Default = MyChar->HeldPickupClass->GetDefaultObject<APickupBase>();
			DisplayPickupName = Default ? Default->PickupName : TEXT("Pickup");
		}
		else
		{
			DisplayPickupName = TEXT("");
		}

		// Warden-specific: push cooldown
		if (AWardenCharacter* Warden = Cast<AWardenCharacter>(MyChar))
		{
			DisplayCanPush = Warden->bCanPush;
		}
	}
}
