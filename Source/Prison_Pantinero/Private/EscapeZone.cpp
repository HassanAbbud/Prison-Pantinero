// EscapeZone.cpp
#include "EscapeZone.h"
#include "PrisonerCharacter.h"
#include "PrisonPatinteroGameMode.h"
#include "Components/BoxComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

AEscapeZone::AEscapeZone()
{
	PrimaryActorTick.bCanEverTick = false;
	bReplicates = true;

	TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
	TriggerBox->SetBoxExtent(FVector(1000.0f, 100.0f, 200.0f));
	TriggerBox->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	SetRootComponent(TriggerBox);
}

void AEscapeZone::BeginPlay()
{
	Super::BeginPlay();

	if (HasAuthority())
	{
		TriggerBox->OnComponentBeginOverlap.AddDynamic(this, &AEscapeZone::OnOverlapBegin);
	}
}

void AEscapeZone::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	APrisonerCharacter* Prisoner = Cast<APrisonerCharacter>(OtherActor);
	if (!Prisoner) return;
	if (Prisoner->bHasEscaped) return;

	Prisoner->bHasEscaped = true;
	Prisoner->AddScore(100);

	if (APrisonPatinteroGameMode* GM = Cast<APrisonPatinteroGameMode>(
		GetWorld()->GetAuthGameMode()))
	{
		GM->OnPrisonerEscaped();
	}

	// Stop prisoner movement
	Prisoner->GetCharacterMovement()->DisableMovement();
}
