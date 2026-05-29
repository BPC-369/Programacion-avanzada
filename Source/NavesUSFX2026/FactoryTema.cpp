// Fill out your copyright notice in the Description page of Project Settings.


#include "FactoryTema.h"

// Sets default values
AFactoryTema::AFactoryTema()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

}

// Called when the game starts or when spawned
void AFactoryTema::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AFactoryTema::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

AEscenario* AFactoryTema::CrearEscenario(FVector Posicion)
{
	// Por defecto no crea nada, las hijas se encargan
	return nullptr;
}

AObstaculo* AFactoryTema::CrearObstaculo(FVector Posicion)
{
	return nullptr;
}

