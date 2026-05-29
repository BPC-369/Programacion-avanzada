// Fill out your copyright notice in the Description page of Project Settings.


#include "Edificio.h"

AEdificio::AEdificio()
{
    // Usamos un cubo básico
    static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaCubo(TEXT("/Game/StarterContent/Shapes/Shape_Cube.Shape_Cube"));

    if (MallaCubo.Succeeded())
    {
        MallaObstaculo->SetStaticMesh(MallaCubo.Object);
    }

    // Lo estiramos en el eje Z para que tenga forma de rascacielos
    SetActorScale3D(FVector(1.0f, 1.0f, 5.0f));
}