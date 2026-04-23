// PrisonerCharacter.cpp
#include "PrisonerCharacter.h"
#include "PrisonPatinteroGameMode.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Net/UnrealNetwork.h"
#include "TimerManager.h"

APrisonerCharacter::APrisonerCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	// Third-person camera
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f;
	CameraBoom->SetRelativeRotation(FRotator(-30.0f, 0.0f, 0.0f));
	CameraBoom->bDoCollisionTest = true;
	CameraBoom->bUsePawnControlRotation = false;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	// Movement
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 540.0f, 0.0f);
	bUseControllerRotationYaw = false;

	WalkSpeed = 400.0f;
	SprintSpeed = 700.0f;
}

void APrisonerCharacter::BeginPlay()
{
	Super::BeginPlay();

	// Add input mapping context for human prisoners
	if (!bIsAI)
	{
		if (APlayerController* PC = Cast<APlayerController>(GetController()))
		{
			if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
				ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
			{
				if (PrisonerMappingContext)
				{
					Subsystem->AddMappingContext(PrisonerMappingContext, 1);
				}
			}
		}
	}
}

void APrisonerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (HasAuthority() && !bHasEscaped)
	{
		CheckEscape();
	}
}

void APrisonerCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
	Super::GetLifetimeReplicatedProps(OutLifetimeProps);

	DOREPLIFETIME(APrisonerCharacter, bIsAI);
	DOREPLIFETIME(APrisonerCharacter, bHasEscaped);
	DOREPLIFETIME(APrisonerCharacter, PushesReceived);
	DOREPLIFETIME(APrisonerCharacter, bIsExhausted);
	DOREPLIFETIME(APrisonerCharacter, PrisonerIndex);
}

void APrisonerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (IA_Move)
		{
			EnhancedInput->BindAction(IA_Move, ETriggerEvent::Triggered, this, &APrisonerCharacter::Move);
		}
		if (IA_Sprint)
		{
			EnhancedInput->BindAction(IA_Sprint, ETriggerEvent::Started, this, &APrisonerCharacter::SprintStart);
			EnhancedInput->BindAction(IA_Sprint, ETriggerEvent::Completed, this, &APrisonerCharacter::SprintStop);
		}
		if (IA_UsePickup)
		{
			EnhancedInput->BindAction(IA_UsePickup, ETriggerEvent::Started, this, &APrisonerCharacter::UsePickupInput);
		}
	}
}

void APrisonerCharacter::Move(const FInputActionValue& Value)
{
	if (bHasEscaped) return;

	FVector2D Input = Value.Get<FVector2D>();

	// Prisoner moves freely in X and Y
	// Input.X = A/D (horizontal), Input.Y = W/S (forward/back)
	FVector Direction = FVector(Input.X, Input.Y, 0.0f);
	AddMovementInput(Direction, 1.0f);
}

void APrisonerCharacter::SprintStart(const FInputActionValue& Value)
{
	StartSprint();
}

void APrisonerCharacter::SprintStop(const FInputActionValue& Value)
{
	StopSprint();
}

void APrisonerCharacter::UsePickupInput(const FInputActionValue& Value)
{
	Server_UsePickup();
}

void APrisonerCharacter::ReceivePush(FVector KnockbackDirection, float KnockbackDistance)
{
	if (!HasAuthority()) return;
	if (bHasEscaped) return;

	// Check push shield
	if (bHasPushShield)
	{
		bHasPushShield = false;
		Multicast_KnockbackEffect(); // Still show visual but no knockback
		return;
	}

	// Apply knockback
	FVector NewLoc = GetActorLocation() + (KnockbackDirection.GetSafeNormal() * KnockbackDistance);
	SetActorLocation(NewLoc);

	// Track pushes for exhaustion
	PushesReceived++;
	if (PushesReceived >= MaxPushesBeforeExhausted && !bIsExhausted)
	{
		bIsExhausted = true;
		GetCharacterMovement()->MaxWalkSpeed = WalkSpeed * ExhaustedSpeedMultiplier;

		GetWorldTimerManager().SetTimer(ExhaustedTimerHandle, this,
			&APrisonerCharacter::ClearExhausted, ExhaustedDuration, false);
	}

	Multicast_KnockbackEffect();
}

void APrisonerCharacter::Multicast_KnockbackEffect_Implementation()
{
	// Play knockback animation/sound on all clients
	// TODO: Play stumble montage, spawn dust particles
}

void APrisonerCharacter::CheckEscape()
{
	if (bHasEscaped) return;

	if (GetActorLocation().Y >= EscapeLineY)
	{
		bHasEscaped = true;
		AddScore(100);

		// Notify game mode
		if (APrisonPatinteroGameMode* GM = Cast<APrisonPatinteroGameMode>(
			GetWorld()->GetAuthGameMode()))
		{
			GM->OnPrisonerEscaped();
		}

		// Disable movement
		GetCharacterMovement()->DisableMovement();

		UE_LOG(LogTemp, Log, TEXT("Prisoner %d escaped!"), PrisonerIndex);
	}
}

void APrisonerCharacter::ClearExhausted()
{
	bIsExhausted = false;
	PushesReceived = 0;
	// Speed will be restored on next Tick via UpdateMovementSpeed()
}
