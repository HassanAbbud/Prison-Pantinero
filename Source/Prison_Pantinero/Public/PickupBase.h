// PickupBase.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PickupBase.generated.h"

UENUM(BlueprintType)
enum class EPickupType : uint8
{
	SpeedBoost,
	PushShield,
	StaminaRefill,
	ScoreMultiplier
};

UCLASS(Abstract)
class PRISON_PANTINERO_API APickupBase : public AActor
{
	GENERATED_BODY()

public:
	APickupBase();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	// ── Components ──
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Pickup")
	class USphereComponent* CollisionSphere;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Pickup")
	class UStaticMeshComponent* PickupMesh;

	// ── Pickup Config ──
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Pickup")
	EPickupType PickupType = EPickupType::SpeedBoost;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Pickup")
	FString PickupName = TEXT("Pickup");

	// ── Audio ──
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "Audio")
	class USoundBase* PickupSound;

	// ── Overlap ──
	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);

	// ── Visual ──
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Visual")
	float BobSpeed = 2.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Visual")
	float BobHeight = 30.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Visual")
	float RotationSpeed = 90.0f;

private:
	FVector InitialLocation;
};
