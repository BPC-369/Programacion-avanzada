// Fill out your copyright notice in the Description page of Project Settings.


#include "Asteroide.h"

AAsteroide::AAsteroide()
{
    // Buscamos una malla con forma de roca espacial
    static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaRoca(TEXT("/Game/StarterContent/Props/SM_Rock.SM_Rock"));

    // Si encuentra la roca, se la pone al componente heredado (MallaObstaculo)
    if (MallaRoca.Succeeded())
    {
        MallaObstaculo->SetStaticMesh(MallaRoca.Object);
    }

    // Puedes darle un tamaño aleatorio si quieres, aquí la hacemos un poco más grande
    SetActorScale3D(FVector(2.0f, 2.0f, 2.0f));
}