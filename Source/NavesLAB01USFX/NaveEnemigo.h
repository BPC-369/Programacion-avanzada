// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NaveEnemigo.generated.h"

class UStaticMeshComponent;
UCLASS()
class NAVESLAB01USFX_API ANaveEnemigo : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ANaveEnemigo();
	UStaticMeshComponent* MallaNave;

	virtual void Tick(float DeltaTime) override;

protected:
	virtual void BeginPlay() override;
	virtual void CambiarColor();
	virtual void Disparar();
	virtual void Moverse(float DeltaTime);
	virtual void Girar90Grados();
	
	float Velocidad;
	float TiempoUltimoGiro;
	float DistanciaVision;
	float CadenciaDisparo; // Tiempo entre cada bala
	float TiempoUltimoDisparo;
	float Vida;

	// La función que hace de "Ojos" (Se llamará en el Tick)
	void BuscarAlJugador();

	// 2. LA FUNCIÓN NATIVA DE UNREAL PARA RECIBIR DAÑO
	// (Esta firma debe escribirse exactamente así, es sagrada para el motor)
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;
};
