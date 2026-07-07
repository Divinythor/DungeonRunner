// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "CharacterAnimInterface.generated.h"

// This class does not need to be modified.
UINTERFACE()
class UCharacterAnimInterface : public UInterface
{
	GENERATED_BODY()
};

/**
 * 
 */
class DUNGEONRUNNER_API ICharacterAnimInterface
{
	GENERATED_BODY()

	// Add interface functions to this class. This is the class that will be inherited to implement this interface.
public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "CharacterAnimInterface")
	void CrouchTransitionEnded();
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "CharacterAnimInterface")
	void ToggleMovementLock(const bool bMovementLocked);
};
