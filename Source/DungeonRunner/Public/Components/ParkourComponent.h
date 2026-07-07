// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ParkourComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class DUNGEONRUNNER_API UParkourComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UParkourComponent();
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	
	bool RequestParkourMove(const ACharacter& Character);

protected:
	virtual void BeginPlay() override;

private:
	bool CanParkour;
	
public:	
	UFUNCTION(BlueprintCallable, Category = "Parkour")
	FORCEINLINE bool GetCanParkour() const { return CanParkour; }
	UFUNCTION(BlueprintCallable, Category = "Parkour")
	FORCEINLINE void SetCanParkour(const bool bCanParkour) { CanParkour = bCanParkour; }
	

		
};
