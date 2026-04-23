// PickupBase.cpp
#include "PickupBase.h"
#include "PPCharacterBase.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"

APickupBase::APickupBase()
{
	PrimaryActorTick.bCanEverTick = true;
	bReplicates = true;

	CollisionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionSphere"));
	CollisionSphere->SetSphereRadius(80.0f);
	CollisionSphere->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	SetRootComponent(CollisionSphere);

	PickupMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PickupMesh"));
	PickupMesh->SetupAttachment(CollisionSphere);
	PickupMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	PickupMesh->SetRelativeScale3D(FVector(0.5f));
}

void APickupBase::BeginPlay()
{
	Super::BeginPlay();
	InitialLocation = GetActorLocation();

	if (HasAuthority())
	{
		CollisionSphere->OnComponentBeginOverlap.AddDynamic(this, &APickupBase::OnOverlapBegin);
	}
}

void APickupBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	FVector NewLoc = InitialLocation;
	NewLoc.Z += FMath::Sin(GetWorld()->GetTimeSeconds() * BobSpeed) * BobHeight;
	SetActorLocation(NewLoc);

	FRotator Rot = GetActorRotation();
	Rot.Yaw += RotationSpeed * DeltaTime;
	SetActorRotation(Rot);
}

void APickupBase::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	APPCharacterBase* Character = Cast<APPCharacterBase>(OtherActor);
	if (!Character) return;

	if (Character->bHasPickup) return;

	// Play pickup sound before destroying
	if (PickupSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, PickupSound, GetActorLocation());
	}

	Character->CollectPickup(GetClass());
	Destroy();
}
