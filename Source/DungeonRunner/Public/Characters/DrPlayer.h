// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DungeonRunnerCharacterBase.h"
#include "InputActionValue.h"
#include "Enums/ECharacterStates.h"
#include "DrPlayer.generated.h"

class UInputAction;
class UInputMappingContext;
class USpringArmComponent;
class UCameraComponent;

UCLASS()
class DUNGEONRUNNER_API ADrPlayer : public ADungeonRunnerCharacterBase
{
	GENERATED_BODY()
	
public:
	ADrPlayer();
	virtual void Tick(float DeltaTime) override;
    	
	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
protected:
	virtual void BeginPlay() override;
	
	// Player Input
	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<UInputMappingContext> CharacterMappingContext;
	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<UInputAction> MoveAction;
	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<UInputAction> LookAction;
	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<UInputAction> JumpAction;
	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<UInputAction> CrouchAction;
	UPROPERTY(EditAnywhere, Category = Input)
	TObjectPtr<UInputAction> SprintAction;
	
	/*
	 * Callbacks for Input
	 */
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	
	// Crouching Logic
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Animation")
	FName ToCrouchTransitionName = FName("CamTransitionDown");
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Animation")
	FName ToStandTransitionName = FName("CamTransitionUp");
	
	virtual void CapsuleTransition();
	virtual void ToggleCrouching() override;
	virtual void OnStartCrouch(float HalfHeightAdjust, float ScaledHalfHeightAdjust) override;
	virtual void OnEndCrouch(float HalfHeightAdjust, float ScaledHalfHeightAdjust) override;
	
private:	
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<USpringArmComponent> SpringArm;
	
	UPROPERTY(VisibleAnywhere)
	TObjectPtr<UCameraComponent> Camera;
	
	UPROPERTY(BlueprintReadWrite, meta = (AllowPrivateAccess = "true"))
	EActionState ActionState = EActionState::EAS_Unoccupied;
};
