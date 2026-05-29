// Fill out your copyright notice in the Description page of Project Settings.


#include "NaveGfe.h"
#include "UObject/ConstructorHelpers.h"

ANaveGfe::ANaveGfe()
{
    // Estadísticas de un tanque/jefe
    Vida = 3000.0f;
    Velocidad = 150.0f;

    static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaAsset(TEXT("/Game/StarterContent/Shapes/Shape_Cone.Shape_Cone"));
    if (MallaAsset.Succeeded())
    {
        mallaNave->SetStaticMesh(MallaAsset.Object);
    }
}