// PrisonPatinteroGameState.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "PrisonPatinteroGameMode.h"
#include "PrisonPatinteroGameState.generated.h"

UCLASS()
class PRISON_PANTINERO_API APrisonPatinteroGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	APrisonPatinteroGameState();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	// ── Replicated Round Data ──
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Round")
	float TimeRemaining = 60.0f;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Round")
	int32 CountdownTime = 3;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Round")
	ERoundState RoundState = ERoundState::WaitingForPlayers;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Round")
	int32 PrisonersEscaped = 0;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Round")
	bool bPrisonersWon = false;

	// ── Replicated Scores ──
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Score")
	int32 WardenScore = 0;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Score")
	TArray<int32> PrisonerScores;

	UFUNCTION(BlueprintCallable, Category = "Score")
	void AddWardenScore(int32 Points);

	UFUNCTION(BlueprintCallable, Category = "Score")
	void AddPrisonerScore(int32 PrisonerIndex, int32 Points);
};
