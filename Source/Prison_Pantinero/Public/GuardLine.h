// GuardLine.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GuardLine.generated.h"

UCLASS()
class PRISON_PANTINERO_API AGuardLine : public AActor
{
	GENERATED_BODY()

public:
	AGuardLine();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visual")
	class UStaticMeshComponent* LineMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visual")
	class UBoxComponent* LineCollision;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GuardLine")
	float LineLength = 2000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "GuardLine")
	float LineWidth = 20.0f;
};
