// PrisonPatinteroGameMode.cpp
#include "PrisonPatinteroGameMode.h"
#include "PrisonPatinteroGameState.h"
#include "PrisonerCharacter.h"
#include "WardenCharacter.h"
#include "PickupBase.h"
#include "PrisonPatinteroPlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "NavigationSystem.h"
#include "Engine/World.h"
#include "TimerManager.h"

APrisonPatinteroGameMode::APrisonPatinteroGameMode()
{
	PrimaryActorTick.bCanEverTick = true;
	DefaultPawnClass = AWardenCharacter::StaticClass();
	GameStateClass = APrisonPatinteroGameState::StaticClass();
	PlayerControllerClass = APrisonPatinteroPlayerController::StaticClass();
}

void APrisonPatinteroGameMode::BeginPlay()
{
	Super::BeginPlay();
	PPGameState = GetGameState<APrisonPatinteroGameState>();
	TimeRemaining = RoundDuration;

	if (PPGameState)
	{
		PPGameState->TimeRemaining = RoundDuration;
		PPGameState->RoundState = ERoundState::WaitingForPlayers;
	}
}

void APrisonPatinteroGameMode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!PPGameState) return;

	switch (CurrentRoundState)
	{
	case ERoundState::Countdown:
		CountdownTimer -= DeltaTime;
		PPGameState->CountdownTime = FMath::CeilToInt(CountdownTimer);
		if (CountdownTimer <= 0.0f)
		{
			StartRound();
		}
		break;

	case ERoundState::RoundActive:
		TimeRemaining -= DeltaTime;
		PPGameState->TimeRemaining = FMath::Max(0.0f, TimeRemaining);
		if (TimeRemaining <= 0.0f)
		{
			EndRound(false);
		}
		break;

	default:
		break;
	}
}

void APrisonPatinteroGameMode::PostLogin(APlayerController* NewPlayer)
{
	Super::PostLogin(NewPlayer);
	UE_LOG(LogTemp, Log, TEXT("Player logged in: %s"), *NewPlayer->GetName());
}

void APrisonPatinteroGameMode::StartCountdown()
{
	CurrentRoundState = ERoundState::Countdown;
	CountdownTimer = CountdownDuration;

	if (PPGameState)
	{
		PPGameState->RoundState = ERoundState::Countdown;
		PPGameState->CountdownTime = FMath::CeilToInt(CountdownDuration);
	}

	SpawnAIPrisoners();
}

void APrisonPatinteroGameMode::StartRound()
{
	CurrentRoundState = ERoundState::RoundActive;
	TimeRemaining = RoundDuration;
	PrisonersEscaped = 0;

	if (PPGameState)
	{
		PPGameState->RoundState = ERoundState::RoundActive;
		PPGameState->TimeRemaining = RoundDuration;
		PPGameState->PrisonersEscaped = 0;
	}

	// Play round start sound
	if (RoundStartSound)
	{
		UGameplayStatics::PlaySound2D(this, RoundStartSound);
	}

	GetWorldTimerManager().SetTimer(
		PickupTimerHandle,
		this,
		&APrisonPatinteroGameMode::SpawnPickup,
		PickupSpawnInterval,
		true,
		PickupSpawnInterval
	);

	UE_LOG(LogTemp, Log, TEXT("Round started! Duration: %.1f seconds"), RoundDuration);
}

void APrisonPatinteroGameMode::EndRound(bool bPrisonersWin)
{
	CurrentRoundState = ERoundState::RoundOver;

	if (PPGameState)
	{
		PPGameState->RoundState = ERoundState::RoundOver;
		PPGameState->bPrisonersWon = bPrisonersWin;
	}

	GetWorldTimerManager().ClearTimer(PickupTimerHandle);

	// Play win/lose sounds
	if (bPrisonersWin)
	{
		if (PrisonersWinSound) UGameplayStatics::PlaySound2D(this, PrisonersWinSound);
		UE_LOG(LogTemp, Log, TEXT("ROUND OVER - Prisoners WIN!"));
	}
	else
	{
		if (WardenWinSound) UGameplayStatics::PlaySound2D(this, WardenWinSound);
		UE_LOG(LogTemp, Log, TEXT("ROUND OVER - Warden WINS!"));
	}
}

void APrisonPatinteroGameMode::OnPrisonerEscaped()
{
	PrisonersEscaped++;

	if (PPGameState)
	{
		PPGameState->PrisonersEscaped = PrisonersEscaped;
	}

	// Play escape sound
	if (EscapeSound)
	{
		UGameplayStatics::PlaySound2D(this, EscapeSound);
	}

	UE_LOG(LogTemp, Log, TEXT("Prisoner escaped! (%d / %d)"), PrisonersEscaped, TotalPrisoners);

	if (PrisonersEscaped >= TotalPrisoners)
	{
		EndRound(true);
	}
}

void APrisonPatinteroGameMode::RestartRound()
{
	PrisonersEscaped = 0;
	TimeRemaining = RoundDuration;
	CurrentRoundState = ERoundState::WaitingForPlayers;

	if (PPGameState)
	{
		PPGameState->RoundState = ERoundState::WaitingForPlayers;
		PPGameState->TimeRemaining = RoundDuration;
		PPGameState->PrisonersEscaped = 0;
		PPGameState->bPrisonersWon = false;
	}

	TArray<AActor*> ExistingPrisoners;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), APrisonerCharacter::StaticClass(), ExistingPrisoners);
	for (AActor* A : ExistingPrisoners)
	{
		if (APrisonerCharacter* P = Cast<APrisonerCharacter>(A))
		{
			if (P->bIsAI)
			{
				P->Destroy();
			}
		}
	}
}

void APrisonPatinteroGameMode::SpawnAIPrisoners()
{
	if (!PrisonerAIClass) return;

	int32 HumanPrisoners = 0;
	int32 PlayerIdx = 0;
	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		if (PlayerIdx > 0)
		{
			HumanPrisoners++;
		}
		PlayerIdx++;
	}

	int32 AIToSpawn = FMath::Max(0, TotalPrisoners - HumanPrisoners);

	UE_LOG(LogTemp, Log, TEXT("Role Balance: %d Human Prisoners, spawning %d AI Prisoners"),
		HumanPrisoners, AIToSpawn);

	for (int32 i = 0; i < AIToSpawn; i++)
	{
		FVector SpawnLoc;
		if (AISpawnPoints.IsValidIndex(i))
		{
			SpawnLoc = AISpawnPoints[i];
		}
		else
		{
			SpawnLoc = FVector(-300.f + (i * 300.f), -800.f, 200.f);
		}

		FActorSpawnParameters Params;
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

		APrisonerCharacter* AIPrisoner = GetWorld()->SpawnActor<APrisonerCharacter>(
			PrisonerAIClass, SpawnLoc, FRotator::ZeroRotator, Params);

		if (AIPrisoner)
		{
			AIPrisoner->bIsAI = true;
			UE_LOG(LogTemp, Log, TEXT("Spawned AI Prisoner %d at %s"), i, *SpawnLoc.ToString());
		}
	}
}

void APrisonPatinteroGameMode::SpawnPickup()
{
	if (CurrentRoundState != ERoundState::RoundActive) return;
	if (PickupClasses.Num() == 0) return;

	TArray<AActor*> ExistingPickups;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), APickupBase::StaticClass(), ExistingPickups);
	if (ExistingPickups.Num() > 0) return;

	int32 Idx = FMath::RandRange(0, PickupClasses.Num() - 1);
	TSubclassOf<APickupBase> PickupClass = PickupClasses[Idx];

	FVector SpawnLoc = FVector(
		FMath::RandRange(PickupSpawnAreaMin.X, PickupSpawnAreaMax.X),
		FMath::RandRange(PickupSpawnAreaMin.Y, PickupSpawnAreaMax.Y),
		PickupSpawnAreaMin.Z
	);

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	GetWorld()->SpawnActor<APickupBase>(PickupClass, SpawnLoc, FRotator::ZeroRotator, Params);
	UE_LOG(LogTemp, Log, TEXT("Spawned pickup at %s"), *SpawnLoc.ToString());
}

UClass* APrisonPatinteroGameMode::GetDefaultPawnClassForController_Implementation(AController* InController)
{
	int32 PlayerIndex = 0;
	for (FConstPlayerControllerIterator It = GetWorld()->GetPlayerControllerIterator(); It; ++It)
	{
		if (It->Get() == InController)
		{
			break;
		}
		PlayerIndex++;
	}

	if (PlayerIndex == 0)
	{
		UE_LOG(LogTemp, Log, TEXT("Player %d assigned as WARDEN"), PlayerIndex);
		return DefaultPawnClass;
	}
	else
	{
		UE_LOG(LogTemp, Log, TEXT("Player %d assigned as PRISONER"), PlayerIndex);
		return PrisonerHumanClass ? PrisonerHumanClass.Get() : APrisonerCharacter::StaticClass();
	}
}
