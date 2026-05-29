// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "FactoryNaves.generated.h"

enum class ETipoNave
{
	Basica,
	Rapida,
	Jefe
};

UCLASS()
class NAVESUSFX2026_API AFactoryNaves : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AFactoryNaves();
	static class ANaves* CrearNave(UWorld* Mundo, ETipoNave TipoNave, FVector Posicion, FRotator Rotacion);
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

};
