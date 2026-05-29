// Fill out your copyright notice in the Description page of Project Settings.


#include "EscenarioTerrestre.h"

AEscenarioTerrestre::AEscenarioTerrestre()
{
    // Usamos el plano básico. Luego en Unreal podrás arrastrarle un material de pasto o tierra.
    static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaSuelo(TEXT("/Game/StarterContent/Shapes/Shape_Plane.Shape_Plane"));

    if (MallaSuelo.Succeeded())
    {
        MallaEscenario->SetStaticMesh(MallaSuelo.Object);
    }

    // Lo hacemos ancho para que cubra la pantalla de la cámara
    SetActorScale3D(FVector(100.0f, 100.0f, 1.0f));
}