// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AbilitySystemInterface.h"
#include "AbilitySystemComponent.h"
#include "Enums/ECharacterMovement.h"
#include "DungeonRunner/Public/Interfaces/CharacterAnimInterface.h"
#include "DungeonRunnerCharacterBase.generated.h"

class UMotionWarpingComponent;

UCLASS()
class DUNGEONRUNNER_API ADungeonRunnerCharacterBase : public ACharacter, public IAbilitySystemInterface, public ICharacterAnimInterface
{
	GENERATED_BODY()

public:
	ADungeonRunnerCharacterBase();	
	virtual void Tick(float DeltaTime) override;	
	
	// Movement Animation Logic
	virtual void CalcGroundSpeed();
	virtual void CalcShouldMove();
	virtual void CalcYawDirection();
	virtual void CrouchTransitionEnded_Implementation() override;
	virtual void ToggleMovementLock_Implementation(const bool bMovementLocked) override;

	// Gameplay Ability System
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const override;
   	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AbilitySystem")
   	TObjectPtr<UAbilitySystemComponent> AbilitySystemComponent;
	
	// Motion Warping Component
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Motion Warping")	
	TObjectPtr<UMotionWarpingComponent> MotionWarpingComponent;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	// Mixed recommended for Player Characters, Minimal for NPCs
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AbilitySystem")
	EGameplayEffectReplicationMode AscReplicationMode =  EGameplayEffectReplicationMode::Mixed;
	
	virtual void PossessedBy(AController* NewController) override;
	virtual void OnRep_PlayerState() override;
	
	// Movement Functions
	virtual void ToggleCrouching();
	virtual void StartSprinting();
	virtual void StopSprinting();

	// Animation Properties
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
	ECrouchTransitionState CrouchState = ECrouchTransitionState::ECTS_Standing;
	bool bShouldMove;
	bool bIsSprinting;
	float GroundSpeed;
	float YawDirection;
	
	// Crouching Properties
    float MeshOffsetZ;
    float CrouchedOffsetZ;
	float StandingLocationZ;
	float CapsuleHalfHeight;
	
	// Movement Properties
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float CrouchSpeed = 300.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float WalkSpeed = 300.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float RunSpeed = 600.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float SprintSpeed = 1000.f;

public:	
	// Getters and Setters
	UFUNCTION(BlueprintCallable, Category = "Animation")
	FORCEINLINE float GetGroundSpeed() const { return GroundSpeed; }
	UFUNCTION(BlueprintCallable, Category = "Animation")
	FORCEINLINE bool GetShouldMove() const { return bShouldMove; }
	UFUNCTION(BlueprintCallable, Category = "Animation")
	FORCEINLINE float GetYawDirection() const { return YawDirection; }
	UFUNCTION(BlueprintCallable, Category = "Animation")
	FORCEINLINE bool GetIsSprinting() const { return bIsSprinting; }
	UFUNCTION(BlueprintCallable, Category = "Animation")
	FORCEINLINE void SetIsSprinting(bool IsSprinting) { IsSprinting ? StartSprinting() : StopSprinting(); }

	/**
	 * Am Ende des Vaults in Blueprint aufrufen.
	 * Setzt die Mesh-Relative-Z-Position auf den korrekten Wert (Crouched oder Standing)
	 * und synchronisiert BaseTranslationOffset, damit das CMC die Mesh-Position nicht zurücksetzt.
	 */
	UFUNCTION(BlueprintCallable, Category = "Vault")
	void OnVaultEnded();
};
