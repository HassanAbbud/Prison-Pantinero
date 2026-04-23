// WardenCharacter.cpp
#include "WardenCharacter.h"
#include "PrisonerCharacter.h"
#include "PrisonPatinteroGameState.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

AWardenCharacter::AWardenCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 1200.0f;
	CameraBoom->SetRelativeRotation(FRotator(-65.0f, 0.0f, 0.0f));
	CameraBoom->bDoCollisionTest = false;
	CameraBoom->bUsePawnControlRotation = false;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 540.0f, 0.0f);
	bUseControllerRotationYaw = false;

	WalkSpeed = 500.0f;
	SprintSpeed = 800.0f;
}

void AWardenCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
			ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			if (WardenMappingContext)
			{
				Subsystem->AddMappingContext(WardenMappingContext, 1);
			}
		}
	}

	FVector Loc = GetActorLocation();
	Loc.Y = GuardLineY;
	SetActorLocation(Loc);
}

void AWardenCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (HasAuthority())
	{
		ConstrainToGuardLine();
	}
}

void AWardenCharacter::ConstrainToGuardLine()
{
	FVector Loc = GetActorLocation();
	Loc.Y = GuardLineY;
	Loc.X = FMath::Clamp(Loc.X, GuardLineMinX, GuardLineMaxX);
	SetActorLocation(Loc);
}

void AWardenCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (IA_Move)
		{
			EnhancedInput->BindAction(IA_Move, ETriggerEvent::Triggered, this, &AWardenCharacter::Move);
		}
		if (IA_Push)
		{
			EnhancedInput->BindAction(IA_Push, ETriggerEvent::Started, this, &AWardenCharacter::PushInput);
		}
		if (IA_Sprint)
		{
			EnhancedInput->BindAction(IA_Sprint, ETriggerEvent::Started, this, &AWardenCharacter::SprintStart);
			EnhancedInput->BindAction(IA_Sprint, ETriggerEvent::Completed, this, &AWardenCharacter::SprintStop);
		}
		if (IA_UsePickup)
		{
			EnhancedInput->BindAction(IA_UsePickup, ETriggerEvent::Started, this, &AWardenCharacter::UsePickupInput);
		}
	}
}

void AWardenCharacter::Move(const FInputActionValue& Value)
{
	FVector2D Input = Value.Get<FVector2D>();
	FVector Direction = FVector(Input.X, 0.0f, 0.0f);
	AddMovementInput(Direction, 1.0f);
}

void AWardenCharacter::PushInput(const FInputActionValue& Value)
{
	if (bCanPush)
	{
		Server_Push();
	}
}

void AWardenCharacter::SprintStart(const FInputActionValue& Value)
{
	StartSprint();
}

void AWardenCharacter::SprintStop(const FInputActionValue& Value)
{
	StopSprint();
}

void AWardenCharacter::UsePickupInput(const FInputActionValue& Value)
{
	Server_UsePickup();
}

void AWardenCharacter::Server_Push_Implementation()
{
	if (!bCanPush) return;
	if (Stamina < PushStaminaCost) return;

	Stamina -= PushStaminaCost;
	bCanPush = false;

	FVector WardenLoc = GetActorLocation();
	FVector WardenForward = GetActorForwardVector();

	TArray<AActor*> AllPrisoners;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), APrisonerCharacter::StaticClass(), AllPrisoners);

	bool bPushedSomeone = false;

	for (AActor* Actor : AllPrisoners)
	{
		APrisonerCharacter* Prisoner = Cast<APrisonerCharacter>(Actor);
		if (!Prisoner) continue;

		FVector ToPrisoner = Prisoner->GetActorLocation() - WardenLoc;
		float Distance = ToPrisoner.Size2D();

		if (Distance <= PushRange)
		{
			FVector ToPrisonerNorm = ToPrisoner.GetSafeNormal2D();
			float Dot = FVector::DotProduct(WardenForward.GetSafeNormal2D(), ToPrisonerNorm);
			float AngleDeg = FMath::RadiansToDegrees(FMath::Acos(Dot));

			if (AngleDeg <= PushHalfAngle)
			{
				FVector KnockbackDir = FVector(0.0f, -1.0f, 0.0f);
				Prisoner->ReceivePush(KnockbackDir, PushKnockbackDistance);
				bPushedSomeone = true;
				AddScore(25);
			}
		}
	}

	Multicast_PushEffect(WardenLoc);

	GetWorldTimerManager().SetTimer(PushCooldownTimer, this,
		&AWardenCharacter::ResetPushCooldown, PushCooldown, false);
}

void AWardenCharacter::Multicast_PushEffect_Implementation(FVector PushOrigin)
{
	// Play push sound on all clients
	if (PushSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, PushSound, PushOrigin);
	}
}

void AWardenCharacter::ResetPushCooldown()
{
	bCanPush = true;
}
