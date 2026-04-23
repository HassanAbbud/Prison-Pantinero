// PPCharacterBase.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PPCharacterBase.generated.h"

UCLASS(Abstract)
class PRISON_PANTINERO_API APPCharacterBase : public ACharacter
{
	GENERATED_BODY()

public:
	APPCharacterBase();

	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

	// ── Stamina ──
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Stats")
	float Stamina = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float MaxStamina = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float StaminaDrainRate = 20.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float StaminaRegenRate = 15.0f;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Stats")
	bool bIsSprinting = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float WalkSpeed = 400.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float SprintSpeed = 700.0f;

	// ── Pickup ──
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Pickup")
	TSubclassOf<class APickupBase> HeldPickupClass;

	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Pickup")
	bool bHasPickup = false;

	UFUNCTION(BlueprintCallable, Category = "Pickup")
	void CollectPickup(TSubclassOf<APickupBase> PickupClass);

	UFUNCTION(Server, Reliable, Category = "Pickup")
	void Server_UsePickup();

	UFUNCTION(NetMulticast, Reliable, Category = "Pickup")
	void Multicast_ApplyPickupEffect(TSubclassOf<APickupBase> PickupClass);

	// ── Score ──
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Score")
	int32 Score = 0;

	UFUNCTION(BlueprintCallable, Category = "Score")
	void AddScore(int32 Points);

	// ── Sprint Input ──
	void StartSprint();
	void StopSprint();

	// ── Speed Boost (from pickup) ──
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Pickup")
	bool bHasSpeedBoost = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pickup")
	float SpeedBoostMultiplier = 1.4f;

	FTimerHandle SpeedBoostTimerHandle;
	void ClearSpeedBoost();

	// ── Push Shield (Prisoner only, but stored here for simplicity) ──
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Pickup")
	bool bHasPushShield = false;

	// ── Score Multiplier ──
	UPROPERTY(Replicated, BlueprintReadOnly, Category = "Pickup")
	bool bHasScoreMultiplier = false;

	FTimerHandle ScoreMultiplierTimerHandle;
	void ClearScoreMultiplier();

protected:
	void UpdateStamina(float DeltaTime);
	void UpdateMovementSpeed();
};
