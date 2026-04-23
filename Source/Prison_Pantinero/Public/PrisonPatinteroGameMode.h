// PrisonPatinteroGameMode.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "PrisonPatinteroGameMode.generated.h"

UENUM(BlueprintType)
enum class ERoundState : uint8
{
	WaitingForPlayers,
	Countdown,
	RoundActive,
	RoundOver
};

UCLASS()
class PRISON_PANTINERO_API APrisonPatinteroGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	APrisonPatinteroGameMode();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void PostLogin(APlayerController* NewPlayer) override;

	// ── Round Config ──
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Round")
	float RoundDuration = 60.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Round")
	float CountdownDuration = 3.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Round")
	float TimeRemaining = 0.0f;

	UPROPERTY(BlueprintReadOnly, Category = "Round")
	ERoundState CurrentRoundState = ERoundState::WaitingForPlayers;

	// ── Tracking ──
	UPROPERTY(BlueprintReadOnly, Category = "Round")
	int32 PrisonersEscaped = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Round")
	int32 TotalPrisoners = 3;

	// ── Functions ──
	UFUNCTION(BlueprintCallable, Category = "Round")
	void StartCountdown();

	UFUNCTION(BlueprintCallable, Category = "Round")
	void StartRound();

	UFUNCTION(BlueprintCallable, Category = "Round")
	void EndRound(bool bPrisonersWin);

	UFUNCTION(BlueprintCallable, Category = "Round")
	void OnPrisonerEscaped();

	UFUNCTION(BlueprintCallable, Category = "Round")
	void RestartRound();

	// ── AI Spawning ──
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	TSubclassOf<class APrisonerCharacter> PrisonerAIClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	TArray<FVector> AISpawnPoints;

	void SpawnAIPrisoners();

	// ── Pickup Spawning ──
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pickups")
	TArray<TSubclassOf<class APickupBase>> PickupClasses;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pickups")
	float PickupSpawnInterval = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pickups")
	FVector PickupSpawnAreaMin = FVector(-500.f, -500.f, 50.f);

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pickups")
	FVector PickupSpawnAreaMax = FVector(500.f, 500.f, 50.f);

	FTimerHandle PickupTimerHandle;
	void SpawnPickup();

	// ── Role Assignment (Host=Warden, Others=Prisoner) ──
	virtual UClass* GetDefaultPawnClassForController_Implementation(AController* InController) override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Classes")
	TSubclassOf<class APrisonerCharacter> PrisonerHumanClass;

	// ── Audio ──
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Audio")
	class USoundBase* RoundStartSound;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Audio")
	class USoundBase* WardenWinSound;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Audio")
	class USoundBase* PrisonersWinSound;

	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Audio")
	class USoundBase* EscapeSound;

private:
	float CountdownTimer = 0.0f;

	UPROPERTY()
	class APrisonPatinteroGameState* PPGameState = nullptr;
};
