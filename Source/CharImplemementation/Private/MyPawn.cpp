#include "MyPawn.h"
#include "MyPlayerController.h"
#include "EnhancedInputComponent.h"
#include "Components/CapsuleComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"

AMyPawn::AMyPawn()
{
	PrimaryActorTick.bCanEverTick = true;

	Capsule = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule"));
	SetRootComponent(Capsule);
	Capsule->SetSimulatePhysics(false);

	SkeletalMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMesh"));
	SkeletalMesh->SetupAttachment(Capsule);
	SkeletalMesh->SetSimulatePhysics(false);

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(Capsule);
	SpringArm->TargetArmLength = 300.0f;
	SpringArm->bUsePawnControlRotation = false;

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);
	Camera->bUsePawnControlRotation = false;

	ForwardMove = 0;
	RightMove = 0;
	YawRotation = 0;
	PitchRotation = 0;
}

void AMyPawn::BeginPlay()
{
	Super::BeginPlay();
}

void AMyPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	//AddActorWorldOffset(GetActorForwardVector() * ForwardMove + GetActorRightVector() * RightMove);
	AddActorLocalOffset(FVector(ForwardMove * DeltaTime, RightMove * DeltaTime, 0));
	AddActorLocalRotation(FRotator(0, YawRotation * DeltaTime, 0));
	Camera->AddLocalRotation(FRotator(-PitchRotation * DeltaTime, 0, 0));

	ForwardMove = 0;
	RightMove = 0;
	YawRotation = 0;
	PitchRotation = 0;
}

void AMyPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent)) {
		if (AMyPlayerController* PlayerController = Cast<AMyPlayerController>(GetController())) {
			if (PlayerController->MoveAction) {
				EnhancedInput->BindAction(
					PlayerController->MoveAction,
					ETriggerEvent::Triggered,
					this,
					&AMyPawn::Move
				);
			}

			if (PlayerController->LookAction) {
				EnhancedInput->BindAction(
					PlayerController->LookAction,
					ETriggerEvent::Triggered,
					this,
					&AMyPawn::Look
				);
			}
		}
	}
}

void AMyPawn::Move(const FInputActionValue& value)
{
	if (!Controller) return;

	const FVector2D MoveInput = value.Get<FVector2D>();

	if (!FMath::IsNearlyZero(MoveInput.X))
	{
		ForwardMove += MoveInput.X * 1000;
	}
	if (!FMath::IsNearlyZero(MoveInput.Y))
	{
		RightMove += MoveInput.Y * 1000;
	}
}

void AMyPawn::Look(const FInputActionValue& value)
{
	const FVector2D RotationInput = value.Get<FVector2D>();

	if (!FMath::IsNearlyZero(RotationInput.X))
	{
		YawRotation += RotationInput.X * 100;
	}
	if (!FMath::IsNearlyZero(RotationInput.Y))
	{
		PitchRotation += RotationInput.Y * 100;
	}
}

