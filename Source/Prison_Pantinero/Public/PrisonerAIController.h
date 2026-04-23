// PrisonerAIController.h
#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "PrisonerAIController.generated.h"

UENUM(BlueprintType)
enum class EPrisonerAIState : uint8
{
	Idle,
	Advancing,
	Evading,
	Feinting
};

UCLASS()
class PRISON_PANTINERO_API APrisonerAIController : public AAIController
{
	GENERATED_BODY()

public:
	APrisonerAIController();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void OnPossess(APawn* InPawn) override;

	// ── AI Parameters ──
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	float DetectWardenRange = 800.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	float EvadeRange = 350.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	float FeintChance = 0.3f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	float FeintDuration = 1.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	float EvasionSideStepDistance = 400.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	FVector EscapeTargetLocation = FVector(2210.0f, -7330.0f, 890.0f);

	UPROPERTY(BlueprintReadOnly, Category = "AI")
	EPrisonerAIState CurrentState = EPrisonerAIState::Idle;

private:
	UPROPERTY()
	class APrisonerCharacter* PrisonerPawn = nullptr;

	UPROPERTY()
	class AWardenCharacter* WardenRef = nullptr;

	void FindWarden();
	void UpdateState(float DeltaTime);

	void ExecuteIdle(float DeltaTime);
	void ExecuteAdvancing(float DeltaTime);
	void ExecuteEvading(float DeltaTime);
	void ExecuteFeinting(float DeltaTime);

	float FeintTimer = 0.0f;
	FVector EvadeTarget = FVector::ZeroVector;
	float StateTimer = 0.0f;

	// Shared coordination via static blackboard
	static int32 AdvancingCount;
	static int32 NextFeintSlot;
};
