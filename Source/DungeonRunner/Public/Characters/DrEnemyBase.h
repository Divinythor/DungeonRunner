// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "DungeonRunnerCharacterBase.h"
#include "DrEnemyBase.generated.h"

UCLASS()
class DUNGEONRUNNER_API ADrEnemyBase : public ADungeonRunnerCharacterBase
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ADrEnemyBase();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
