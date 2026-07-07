// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/DrPlayer.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/CharacterMovementComponent.h"

ADrPlayer::ADrPlayer()
{
	PrimaryActorTick.bCanEverTick = true;

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(GetRootComponent());
	SpringArm->TargetArmLength = 300.f;
	SpringArm->bUsePawnControlRotation = true;

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);
	Camera->bUsePawnControlRotation = false;
	
	CapsuleHalfHeight = GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
}

void ADrPlayer::BeginPlay()
{
	Super::BeginPlay();
	
	Tags.Add(TEXT("PlayerCharacter"));
	if (const TObjectPtr<APlayerController> PlayerController = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(CharacterMappingContext, 0);
		}
	}
}

void ADrPlayer::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	if (CrouchState == ECrouchTransitionState::ECTS_EnteringCrouch || CrouchState == ECrouchTransitionState::ECTS_ExitingCrouch)
	{
		CapsuleTransition();
	}
}

void ADrPlayer::Move(const FInputActionValue& Value)
{
	if (ActionState != EActionState::EAS_Unoccupied) return;
	
	const FVector2D MoveVector = Value.Get<FVector2D>();
	const FRotator YawRotation(0.f, Controller->GetControlRotation().Yaw, 0.f);
	
	AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X), MoveVector.Y);
	AddMovementInput(FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y), MoveVector.X);
}

void ADrPlayer::Look(const FInputActionValue& Value)
{
	const FVector2D LookAxisValue = Value.Get<FVector2D>();
	if (GetController())
	{
		AddControllerYawInput(LookAxisValue.X);
		AddControllerPitchInput(LookAxisValue.Y);
	}
}

void ADrPlayer::CapsuleTransition()
{	
	if (const TObjectPtr<UAnimInstance> AnimInstance = GetMesh()->GetAnimInstance())
	{
		const FVector MeshRelativeLocation = GetMesh()->GetRelativeLocation();
		const float LocationOffsetZ = CapsuleHalfHeight - GetCharacterMovement()->CrouchedHalfHeight;
		if (CrouchState == ECrouchTransitionState::ECTS_EnteringCrouch)
		{
        	const float Alpha = AnimInstance->GetCurveValue(ToCrouchTransitionName);
        	GetCapsuleComponent()->SetCapsuleHalfHeight(FMath::Lerp(CapsuleHalfHeight, GetCharacterMovement()->CrouchedHalfHeight, Alpha));			
			GetMesh()->SetRelativeLocation(FVector(MeshRelativeLocation.X, MeshRelativeLocation.Y, FMath::Lerp(MeshOffsetZ, CrouchedOffsetZ, Alpha)));
			SetActorLocation(FVector(GetActorLocation().X, GetActorLocation().Y, StandingLocationZ - LocationOffsetZ * Alpha));
		}		
		else if (CrouchState == ECrouchTransitionState::ECTS_ExitingCrouch)
        {
			const float Alpha = AnimInstance->GetCurveValue(ToStandTransitionName);
			GetCapsuleComponent()->SetCapsuleHalfHeight(FMath::Lerp(GetCharacterMovement()->CrouchedHalfHeight, CapsuleHalfHeight, Alpha));
			GetMesh()->SetRelativeLocation(FVector(MeshRelativeLocation.X, MeshRelativeLocation.Y, FMath::Lerp(CrouchedOffsetZ, MeshOffsetZ, Alpha)));
			SetActorLocation(FVector(GetActorLocation().X, GetActorLocation().Y, (StandingLocationZ - LocationOffsetZ) + LocationOffsetZ * Alpha));
        }
	}
}

void ADrPlayer::ToggleCrouching()
{
	if (bIsSprinting) return;
	Super::ToggleCrouching();
}

void ADrPlayer::OnStartCrouch(const float HalfHeightAdjust, const float ScaledHalfHeightAdjust)
{
	Super::OnStartCrouch(HalfHeightAdjust, ScaledHalfHeightAdjust);
	
	GetMesh()->SetRelativeLocation(FVector(GetMesh()->GetRelativeLocation().X, GetMesh()->GetRelativeLocation().Y, CrouchedOffsetZ));
	CacheInitialMeshOffset(GetMesh()->GetRelativeLocation(), GetMesh()->GetRelativeRotation());
}

void ADrPlayer::OnEndCrouch(const float HalfHeightAdjust, const float ScaledHalfHeightAdjust)
{
	Super::OnEndCrouch(HalfHeightAdjust, ScaledHalfHeightAdjust);
}

void ADrPlayer::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	
	if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ADrPlayer::Move);
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ADrPlayer::Look);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Triggered, this, &ACharacter::Jump);
		EnhancedInputComponent->BindAction(CrouchAction, ETriggerEvent::Started, this, &ADrPlayer::ToggleCrouching);
		EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Ongoing, this, &ADrPlayer::StartSprinting);
		EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Completed, this, &ADrPlayer::StopSprinting);
	}
}
