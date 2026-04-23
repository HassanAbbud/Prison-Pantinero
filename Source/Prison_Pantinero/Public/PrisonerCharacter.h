// PrisonerCharacter.h
#pragma once

#include "CoreMinimal.h"
#include "PPCharacterBase.h"
#include "InputActionValue.h"
#include "PrisonerCharacter.generated.h"

UCLASS()
class PRISON_PANTINERO_API APrisonerCharacter : public APPCharacterBase
{
	GENERATED_BODY()

public:
	APrisonerCharacter();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	// ── Camera ──
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	class USpringArmComponent* CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	class UCameraComponent* FollowCamera;

	// ── AI Flag ──
	UPROPERTY(Replicated, BlueprintReadWrite, Category = "AI")
	bool bIsAI = false;

	// ── Escape ──
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Escape")
	float EscapeLineY = 600.0f;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Escape")
	bool bHasEscaped = false;

	// ── Resilience (push counter) ──
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Stats")
	int32 PushesReceived = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	int32 MaxPushesBeforeExhausted = 3;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Stats")
	bool bIsExhausted = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float ExhaustedDuration = 5.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float ExhaustedSpeedMultiplier = 0.5f;

	// ── Push Reception ──
	UFUNCTION(BlueprintCallable, Category = "Push")
	void ReceivePush(FVector KnockbackDirection, float KnockbackDistance);

	UFUNCTION(NetMulticast, Reliable)
	void Multicast_KnockbackEffect();

	// ── Prisoner Index (for scoring) ──
	UPROPERTY(Replicated, BlueprintReadWrite, Category = "Score")
	int32 PrisonerIndex = 0;

	// ── Input Actions (assign in Blueprint) ──
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	class UInputMappingContext* PrisonerMappingContext;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	class UInputAction* IA_Move;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	class UInputAction* IA_Sprint;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	class UInputAction* IA_UsePickup;

	// ── Input Handlers ──
	void Move(const FInputActionValue& Value);
	void SprintStart(const FInputActionValue& Value);
	void SprintStop(const FInputActionValue& Value);
	void UsePickupInput(const FInputActionValue& Value);

private:
	void CheckEscape();

	FTimerHandle ExhaustedTimerHandle;
	void ClearExhausted();
};
