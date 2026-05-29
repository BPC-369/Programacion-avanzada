// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "FactoryTema.h"
#include "FactoryTemaEspacial.generated.h"

/**
 * 
 */
UCLASS()
class NAVESUSFX2026_API AFactoryTemaEspacial : public AFactoryTema
{
	GENERATED_BODY()
public:
    virtual AEscenario* CrearEscenario(FVector Posicion) override;
    virtual AObstaculo* CrearObstaculo(FVector Posicion) override;
};
