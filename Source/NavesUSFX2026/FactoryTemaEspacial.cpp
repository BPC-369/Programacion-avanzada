// Fill out your copyright notice in the Description page of Project Settings.


#include "FactoryTemaEspacial.h"
#include "EscenarioEspacial.h"
#include "Asteroide.h"
#include "Engine/World.h"

AEscenario* AFactoryTemaEspacial::CrearEscenario(FVector Posicion)
{
    UWorld* Mundo = GetWorld();
    if (Mundo != nullptr)
    {
        return Mundo->SpawnActor<AEscenarioEspacial>(AEscenarioEspacial::StaticClass(), Posicion, FRotator::ZeroRotator);
    }
    return nullptr;
}

AObstaculo* AFactoryTemaEspacial::CrearObstaculo(FVector Posicion)
{
    UWorld* Mundo = GetWorld();
    if (Mundo != nullptr)
    {
        return Mundo->SpawnActor<AAsteroide>(AAsteroide::StaticClass(), Posicion, FRotator::ZeroRotator);
    }
    return nullptr;
}