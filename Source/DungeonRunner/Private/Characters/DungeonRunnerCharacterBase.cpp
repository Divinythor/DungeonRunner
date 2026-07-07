// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/DungeonRunnerCharacterBase.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h"
#include "MotionWarpingComponent.h"

// Sets default values
ADungeonRunnerCharacterBase::ADungeonRunnerCharacterBase()
{
	PrimaryActorTick.bCanEverTick = true;
	
	// Add the ability system component
	AbilitySystemComponent = CreateDefaultSubobject<UAbilitySystemComponent>(TEXT("AbilitySystemComponent"));
	AbilitySystemComponent->SetIsReplicated(true);
	AbilitySystemComponent->SetReplicationMode(AscReplicationMode);
	
	// Collision Capsule Size
	GetCapsuleComponent()->InitCapsuleSize(35.f, 90.f);
	CapsuleHalfHeight = GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
	
	// Controller rotation does not affect the character's rotation
	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;
	
	// Character Movement settings
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.f, 500.f, 0.f);	
	GetCharacterMovement()->JumpZVelocity = 500.f;
	GetCharacterMovement()->AirControl = 0.35f;
	GetCharacterMovement()->MaxWalkSpeedCrouched = CrouchSpeed;
	GetCharacterMovement()->CrouchedHalfHeight = 60.f;
	GetCharacterMovement()->MaxWalkSpeed = RunSpeed;
	GetCharacterMovement()->MinAnalogWalkSpeed = 20.f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.f;
    		
	// Add Motion Warping
	MotionWarpingComponent = CreateDefaultSubobject<UMotionWarpingComponent>(TEXT("MotionWarpingComponent"));
}

// Called when the game starts or when spawned
void ADungeonRunnerCharacterBase::BeginPlay()
{
	Super::BeginPlay();
	// Mesh Relative Location
	MeshOffsetZ =  GetMesh()->GetRelativeLocation().Z;
	CrouchedOffsetZ = MeshOffsetZ + (GetCapsuleComponent()->GetScaledCapsuleHalfHeight() - GetCharacterMovement()->CrouchedHalfHeight);
}

// Called every frame
void ADungeonRunnerCharacterBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);	
	CalcGroundSpeed();
	CalcShouldMove();
	CalcYawDirection();
}

void ADungeonRunnerCharacterBase::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	
	if (AbilitySystemComponent)
	{
		AbilitySystemComponent->InitAbilityActorInfo(this, this);
	}
}

void ADungeonRunnerCharacterBase::OnRep_PlayerState()
{
	Super::OnRep_PlayerState();
	
	if (AbilitySystemComponent)
	{
		AbilitySystemComponent->InitAbilityActorInfo(this, this);
	}
}

// Movement & Animation Functionality
void ADungeonRunnerCharacterBase::StartSprinting()
{
	if (bIsCrouched) ToggleCrouching();
	bIsSprinting = true;
	GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
}

void ADungeonRunnerCharacterBase::StopSprinting()
{
	bIsSprinting = false;
	GetCharacterMovement()->MaxWalkSpeed = RunSpeed;
}

void ADungeonRunnerCharacterBase::ToggleCrouching()
{	
	UE_LOG(LogTemp, Warning, TEXT("CrouchState: %d \n StandingLocationZ: %f \n Actor Location: %f"), static_cast<int32>(CrouchState), StandingLocationZ, GetActorLocation().Z);
	if (CrouchState == ECrouchTransitionState::ECTS_Standing) StandingLocationZ = GetActorLocation().Z;
	if (CrouchState == ECrouchTransitionState::ECTS_Crouched) StandingLocationZ = GetActorLocation().Z + (CapsuleHalfHeight - GetCharacterMovement()->CrouchedHalfHeight);
	
	if (CrouchState == ECrouchTransitionState::ECTS_Standing || CrouchState == ECrouchTransitionState::ECTS_ExitingCrouch)
		CrouchState = ECrouchTransitionState::ECTS_EnteringCrouch;
	
	else if (CrouchState == ECrouchTransitionState::ECTS_Crouched || CrouchState == ECrouchTransitionState::ECTS_EnteringCrouch)
		CrouchState = ECrouchTransitionState::ECTS_ExitingCrouch;
	
	UE_LOG(LogTemp, Warning, TEXT("CrouchState: %d \n StandingLocationZ: %f \n Actor Location: %f"), static_cast<int32>(CrouchState), StandingLocationZ, GetActorLocation().Z);
	
	Execute_ToggleMovementLock(this, true);
}

void ADungeonRunnerCharacterBase::CrouchTransitionEnded_Implementation()
{
	if (CrouchState == ECrouchTransitionState::ECTS_EnteringCrouch)
	{
		CrouchState = ECrouchTransitionState::ECTS_Crouched;
		Execute_ToggleMovementLock(this, false);
		Crouch();
	}
	if (CrouchState == ECrouchTransitionState::ECTS_ExitingCrouch)
	{
		CrouchState = ECrouchTransitionState::ECTS_Standing;
		Execute_ToggleMovementLock(this, false);
		UnCrouch();
	}
}

void ADungeonRunnerCharacterBase::ToggleMovementLock_Implementation(const bool bMovementLocked)
{
	if (bMovementLocked) GetCharacterMovement()->DisableMovement();
	else GetCharacterMovement()->SetMovementMode(MOVE_Walking);
}

// Movement Animation Calculation
void ADungeonRunnerCharacterBase::CalcGroundSpeed()
{
	GroundSpeed = GetCharacterMovement()->Velocity.Size2D();
}

void ADungeonRunnerCharacterBase::CalcShouldMove()
{
	bShouldMove = GroundSpeed > 0.01f && GetCharacterMovement()->GetCurrentAcceleration() != FVector::ZeroVector;
}

void ADungeonRunnerCharacterBase::CalcYawDirection()
{
	const FVector VelocityDirection = GetCharacterMovement()->Velocity.GetSafeNormal2D();
	if (VelocityDirection == FVector::ZeroVector)
	{
		YawDirection = 0.f;
		return;
	}
	const float Dot = FVector::DotProduct(GetActorForwardVector(), VelocityDirection);
	const float CrossZ = FVector::CrossProduct(VelocityDirection, GetActorForwardVector()).Z;
	YawDirection = FMath::RadiansToDegrees(FMath::Atan2(CrossZ, Dot));
	if (GetCharacterMovement()->bOrientRotationToMovement)
	{
		YawDirection = FMath::Clamp(YawDirection, -45.f, 45.f);
	}
}

class UAbilitySystemComponent* ADungeonRunnerCharacterBase::GetAbilitySystemComponent() const
{
	return AbilitySystemComponent;
}

void ADungeonRunnerCharacterBase::OnVaultEnded()
{
	// Setzt die Mesh-Z-Relative-Position auf den zum aktuellen Crouch-State passenden Wert
	// und synchronisiert BaseTranslationOffset, damit das CMC die Position nicht im nächsten Tick überschreibt.
	const float CorrectMeshZ = bIsCrouched ? CrouchedOffsetZ : MeshOffsetZ;
	const FVector CurrentRelLoc = GetMesh()->GetRelativeLocation();
	GetMesh()->SetRelativeLocation(FVector(CurrentRelLoc.X, CurrentRelLoc.Y, CorrectMeshZ));
	CacheInitialMeshOffset(GetMesh()->GetRelativeLocation(), GetMesh()->GetRelativeRotation());
}




