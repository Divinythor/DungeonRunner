// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

UENUM(BlueprintType)
enum class ECrouchTransitionState : uint8
{
	ECTS_Standing UMETA(DisplayName = "Standing"),
	ECTS_EnteringCrouch UMETA(DisplayName = "Entering Crouch"),
	ECTS_Crouched UMETA(DisplayName = "Crouched"),
	ECTS_ExitingCrouch UMETA(DisplayName = "Exiting Crouch")
};

UENUM(BlueprintType)
enum class EProceduralHandLocation : uint8
{
	EPHL_None UMETA(DisplayName = "None"),
	EPHL_LeftHand UMETA(DisplayName = "Left Hand"),
	EPHL_RightHand UMETA(DisplayName = "Right Hand"),
	EPHL_BothHands UMETA(DisplayName = "Both Hands")
};