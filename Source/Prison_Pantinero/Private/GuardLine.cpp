// GuardLine.cpp
#include "GuardLine.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"

AGuardLine::AGuardLine()
{
	PrimaryActorTick.bCanEverTick = false;

	LineCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("LineCollision"));
	LineCollision->SetBoxExtent(FVector(1000.0f, 10.0f, 5.0f));
	LineCollision->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	SetRootComponent(LineCollision);

	LineMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LineMesh"));
	LineMesh->SetupAttachment(LineCollision);
	LineMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	// Assign a flat plane mesh + emissive yellow material in Blueprint
}
