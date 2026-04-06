// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Bala.generated.h"

class UStaticMeshComponent;
class UProjectileMovementComponent;
UCLASS()
class NAVESLAB01USFX_API ABala : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABala();
	UStaticMeshComponent* MallaBala;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

private:
	UProjectileMovementComponent* MovimientoBala;

	// El "Sensor" de choques. ¡UFUNCTION es obligatorio para los eventos de física!
	UFUNCTION()
	void AlChocar(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit);
};
