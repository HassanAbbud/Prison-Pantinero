// EscapeZone.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "EscapeZone.generated.h"

UCLASS()
class PRISON_PANTINERO_API AEscapeZone : public AActor
{
	GENERATED_BODY()

public:
	AEscapeZone();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Zone")
	class UBoxComponent* TriggerBox;

	UFUNCTION()
	void OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);

protected:
	virtual void BeginPlay() override;
};
