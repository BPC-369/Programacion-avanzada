// Fill out your copyright notice in the Description page of Project Settings.


#include "NaveEnemigoDespistado.h"

ANaveEnemigoDespistado::ANaveEnemigoDespistado()
{
	PrimaryActorTick.bCanEverTick = true;
}

void ANaveEnemigoDespistado::BeginPlay()
{
	Super::BeginPlay();
	CambiarColor();
}

void ANaveEnemigoDespistado::CambiarColor()
{
	// 1. Convertimos el material en uno "Dinámico" que C++ pueda editar
	UMaterialInstanceDynamic* MaterialDinamico = MallaNave->CreateAndSetMaterialInstanceDynamic(0);
	if (MaterialDinamico)
	{
		// 2. Inyectamos el color ROJO a la variable "ColorBase" (¡Asegúrate que sea el mismo nombre en el editor!)
		MaterialDinamico->SetVectorParameterValue(TEXT("ColorBase"), FLinearColor::Yellow);
	}
}

