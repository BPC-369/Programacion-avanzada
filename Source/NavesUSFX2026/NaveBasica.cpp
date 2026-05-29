// Fill out your copyright notice in the Description page of Project Settings.


#include "NaveBasica.h"
#include "UObject/ConstructorHelpers.h"

ANaveBasica::ANaveBasica()
{
    Vida = 100.0f;
    Velocidad = 500.0f;

    static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaAsset(TEXT("/Game/StarterContent/Shapes/Shape_Cone.Shape_Cone"));
    if (MallaAsset.Succeeded())
    {
        mallaNave->SetStaticMesh(MallaAsset.Object);
    }
}