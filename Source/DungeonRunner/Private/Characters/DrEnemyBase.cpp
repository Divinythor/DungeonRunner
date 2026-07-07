// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/DrEnemyBase.h"


// Sets default values
ADrEnemyBase::ADrEnemyBase()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	AbilitySystemComponent->SetReplicationMode(EGameplayEffectReplicationMode::Minimal);
}

// Called when the game starts or when spawned
void ADrEnemyBase::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ADrEnemyBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}
