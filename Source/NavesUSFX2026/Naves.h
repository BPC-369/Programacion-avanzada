// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Naves.generated.h"

class UStaticMeshComponent;
UCLASS()
class NAVESUSFX2026_API ANaves : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ANaves();

protected:
	UStaticMeshComponent* mallaNave;
	virtual void BeginPlay() override;

	float Vida;
	float Velocidad;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
