// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Muro.h"
#include "GeneradorLaberinto.generated.h"

UCLASS()
class NAVESLAB01USFX_API AGeneradorLaberinto : public AActor
{
	GENERATED_BODY()
	
public:
	AGeneradorLaberinto();

protected:
	virtual void BeginPlay() override;

private:
	// El Contenedor
	TArray<TSubclassOf<AMuro>> PoolDeMuros;

	// ¡Aquí están las variables que faltaban!
	TSubclassOf<AMuro> ClaseMuroNormal;
	TSubclassOf<AMuro> ClaseMuroTrampa;
	TSubclassOf<AMuro> ClaseMuroMovible;
	TSubclassOf<AMuro> ClaseMuroBloqueo;

	// Frecuencias
	int32 FrecuenciaNormal;
	int32 FrecuenciaTrampa;
	int32 FrecuenciaMovible;
	int32 FrecuenciaBloqueo;

	// Dimensiones
	int32 AnchoLaberinto;
	int32 LargoLaberinto;
	float TamanoCelda;
	//
	float Ancho;
	float Alto;

	void ConfigurarContenedor();
	void DesplegarEnemigos();
};
