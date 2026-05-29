// Fill out your copyright notice in the Description page of Project Settings.


#include "Naves.h"

// Sets default values
ANaves::ANaves()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
    mallaNave = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaNaveComponente"));
    RootComponent = mallaNave;

    FString faccion = TEXT("enemigo");
    Vida = 100.0f;
    Velocidad = 500.0f;
}

// Called when the game starts or when spawned
void ANaves::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ANaves::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void ANaves::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

