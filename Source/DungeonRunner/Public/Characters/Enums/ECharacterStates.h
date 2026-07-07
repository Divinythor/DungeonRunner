// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

UENUM(BlueprintType)
enum class EActionState : uint8
{
	EAS_Unoccupied UMETA(DisplayName = "EAS_Unoccupied"),
	EAS_Attacking UMETA(DisplayName = "EAS_Attacking"),
	EAS_Jumping UMETA(DisplayName = "EAS_Jumping")
};