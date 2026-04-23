// PrisonerAIController.cpp
#include "PrisonerAIController.h"
#include "PrisonerCharacter.h"
#include "WardenCharacter.h"
#include "PrisonPatinteroGameState.h"
#include "PrisonPatinteroGameMode.h"
#include "NavigationSystem.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/CharacterMovementComponent.h"

// Static coordination variables
int32 APrisonerAIController::AdvancingCount = 0;
int32 APrisonerAIController::NextFeintSlot = 0;

APrisonerAIController::APrisonerAIController()
{
	PrimaryActorTick.bCanEverTick = true;
}

void APrisonerAIController::BeginPlay()
{
	Super::BeginPlay();
	FindWarden();
}

void APrisonerAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);
	PrisonerPawn = Cast<APrisonerCharacter>(InPawn);
}

void APrisonerAIController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!PrisonerPawn) return;
	if (PrisonerPawn->bHasEscaped) return;

	// Only run AI on server
	if (!HasAuthority()) return;

	// Check round state
	APrisonPatinteroGameState* GS = Cast<APrisonPatinteroGameState>(
		GetWorld()->GetGameState());
	if (!GS || GS->RoundState != ERoundState::RoundActive) return;

	if (!WardenRef)
	{
		FindWarden();
	}

	UpdateState(DeltaTime);

	switch (CurrentState)
	{
	case EPrisonerAIState::Idle:
		ExecuteIdle(DeltaTime);
		break;
	case EPrisonerAIState::Advancing:
		ExecuteAdvancing(DeltaTime);
		break;
	case EPrisonerAIState::Evading:
		ExecuteEvading(DeltaTime);
		break;
	case EPrisonerAIState::Feinting:
		ExecuteFeinting(DeltaTime);
		break;
	}
}

void APrisonerAIController::FindWarden()
{
	TArray<AActor*> Wardens;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AWardenCharacter::StaticClass(), Wardens);
	if (Wardens.Num() > 0)
	{
		WardenRef = Cast<AWardenCharacter>(Wardens[0]);
	}
}

void APrisonerAIController::UpdateState(float DeltaTime)
{
	if (!WardenRef || !PrisonerPawn) return;

	float DistToWarden = FVector::Dist2D(
		PrisonerPawn->GetActorLocation(),
		WardenRef->GetActorLocation());

	StateTimer += DeltaTime;

	switch (CurrentState)
	{
	case EPrisonerAIState::Idle:
		// Start advancing after brief delay
		if (StateTimer > FMath::RandRange(0.5f, 2.0f))
		{
			// Coordination: should this AI feint?
			if (FMath::FRand() < FeintChance && AdvancingCount > 0)
			{
				CurrentState = EPrisonerAIState::Feinting;
				FeintTimer = FeintDuration;
			}
			else
			{
				CurrentState = EPrisonerAIState::Advancing;
				AdvancingCount++;
			}
			StateTimer = 0.0f;
		}
		break;

	case EPrisonerAIState::Advancing:
		// If warden is close, evade
		if (DistToWarden < EvadeRange)
		{
			CurrentState = EPrisonerAIState::Evading;
			AdvancingCount = FMath::Max(0, AdvancingCount - 1);
			StateTimer = 0.0f;

			// Pick a side to evade to
			float Side = (FMath::FRand() > 0.5f) ? 1.0f : -1.0f;
			EvadeTarget = PrisonerPawn->GetActorLocation() +
				FVector(Side * EvasionSideStepDistance, -200.0f, 0.0f);
		}
		break;

	case EPrisonerAIState::Evading:
		// Once far enough from warden, go back to advancing
		if (DistToWarden > DetectWardenRange || StateTimer > 2.0f)
		{
			CurrentState = EPrisonerAIState::Advancing;
			AdvancingCount++;
			StateTimer = 0.0f;
		}
		break;

	case EPrisonerAIState::Feinting:
		FeintTimer -= DeltaTime;
		if (FeintTimer <= 0.0f)
		{
			// After feint, rush forward
			CurrentState = EPrisonerAIState::Advancing;
			AdvancingCount++;
			StateTimer = 0.0f;
		}
		break;
	}
}

void APrisonerAIController::ExecuteIdle(float DeltaTime)
{
	// Stand still, maybe sway slightly
	StopMovement();
}

void APrisonerAIController::ExecuteAdvancing(float DeltaTime)
{
	// Move toward the escape zone using NavMesh
	UNavigationSystemV1* NavSys = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld());
	if (!NavSys) return;

	FVector Goal = EscapeTargetLocation;

	// Offset goal slightly based on prisoner index to spread them out
	if (PrisonerPawn)
	{
		Goal.X += (PrisonerPawn->PrisonerIndex - 1) * 250.0f;
	}

	MoveToLocation(Goal, 50.0f);
}

void APrisonerAIController::ExecuteEvading(float DeltaTime)
{
	// Move to the evasion target (sidestep)
	MoveToLocation(EvadeTarget, 50.0f);
}

void APrisonerAIController::ExecuteFeinting(float DeltaTime)
{
	// Move forward slightly then stop (bait the warden)
	FVector FeintTarget = PrisonerPawn->GetActorLocation() + FVector(0.0f, 100.0f, 0.0f);
	MoveToLocation(FeintTarget, 30.0f);

	// Stop after brief advance
	if (FeintTimer < FeintDuration * 0.5f)
	{
		StopMovement();
	}
}
