// Fill out your copyright notice in the Description page of Project Settings.


#include "EscenarioEspacial.h"

AEscenarioEspacial::AEscenarioEspacial()
{
    // Buscamos un plano básico (puedes cambiar la ruta por la de tu propia malla estelar si tienes una)
    static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaFondo(TEXT("Material'/Game/materiales/M_FondoEspacio_Mat.M_FondoEspacio_Mat'"));

    if (MallaFondo.Succeeded())
    {
        MallaEscenario->SetStaticMesh(MallaFondo.Object);
    }

    SetActorScale3D(FVector(150.0f, 150.0f, 100.0f));
}