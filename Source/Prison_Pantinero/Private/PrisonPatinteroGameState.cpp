// PrisonPatinteroGameState.cpp
#include "PrisonPatinteroGameState.h"
#include "Net/UnrealNetwork.h"

APrisonPatinteroGameState::APrisonPatinteroGameState()
{
	bReplicates = true;
	PrisonerScores.Init(0, 3); // 3 prisoners max
}

void APrisonPatinteroGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(APrisonPatinteroGameState, TimeRemaining);
	DOREPLIFETIME(APrisonPatinteroGameState, CountdownTime);
	DOREPLIFETIME(APrisonPatinteroGameState, RoundState);
	DOREPLIFETIME(APrisonPatinteroGameState, PrisonersEscaped);
	DOREPLIFETIME(APrisonPatinteroGameState, bPrisonersWon);
	DOREPLIFETIME(APrisonPatinteroGameState, WardenScore);
	DOREPLIFETIME(APrisonPatinteroGameState, PrisonerScores);
}

void APrisonPatinteroGameState::AddWardenScore(int32 Points)
{
	if (HasAuthority())
	{
		WardenScore += Points;
	}
}

void APrisonPatinteroGameState::AddPrisonerScore(int32 PrisonerIndex, int32 Points)
{
	if (HasAuthority() && PrisonerScores.IsValidIndex(PrisonerIndex))
	{
		PrisonerScores[PrisonerIndex] += Points;
	}
}
