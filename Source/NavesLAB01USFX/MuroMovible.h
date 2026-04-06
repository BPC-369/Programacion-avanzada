// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Muro.h"
#include "MuroMovible.generated.h"

/**
 * 
 */
UCLASS()
class NAVESLAB01USFX_API AMuroMovible : public AMuro
{
	GENERATED_BODY()
public:
	AMuroMovible();

protected:
	virtual void BeginPlay() override;
	virtual void CambiarColor() override;
	virtual void accionMuro() override;
public:
	virtual void Tick(float DeltaTime) override;
private:
	// Memoria espacial
	FVector PosicionInicial;
	FVector PosicionObjetivo;

	// Configuración
	float AlturaElevacion;

	// El "Reloj" interno del muro
	FTimerHandle TemporizadorMovimiento;

	// La función que se ejecutará cada 2 segundos
	void AlternarPosicion();
};
