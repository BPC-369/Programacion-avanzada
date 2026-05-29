// Fill out your copyright notice in the Description page of Project Settings.


#include "FactoryTemaTerrestre.h"
#include "EscenarioTerrestre.h"
#include "Edificio.h"
#include "Engine/World.h"

AEscenario* AFactoryTemaTerrestre::CrearEscenario(FVector Posicion)
{
    UWorld* Mundo = GetWorld();
    if (Mundo != nullptr)
    {
        return Mundo->SpawnActor<AEscenarioTerrestre>(AEscenarioTerrestre::StaticClass(), Posicion, FRotator::ZeroRotator);
    }
    return nullptr;
}

AObstaculo* AFactoryTemaTerrestre::CrearObstaculo(FVector Posicion)
{
    UWorld* Mundo = GetWorld();
    if (Mundo != nullptr)
    {
        return Mundo->SpawnActor<AEdificio>(AEdificio::StaticClass(), Posicion, FRotator::ZeroRotator);
    }
    return nullptr;
}
