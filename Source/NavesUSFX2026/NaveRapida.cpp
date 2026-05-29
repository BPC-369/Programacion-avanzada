// Fill out your copyright notice in the Description page of Project Settings.


#include "NaveRapida.h"
#include "UObject/ConstructorHelpers.h"

ANaveRapida::ANaveRapida()
{
    Vida = 30.0f;
    Velocidad = 1500.0f;

    static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaAsset(TEXT("/Game/StarterContent/Shapes/Shape_Cone.Shape_Cone"));
    if (MallaAsset.Succeeded())
    {
        mallaNave->SetStaticMesh(MallaAsset.Object);
    }
}