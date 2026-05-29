// Fill out your copyright notice in the Description page of Project Settings.


#include "FactoryNaves.h"
#include "NaveBasica.h"
#include "NaveRapida.h"
#include "NaveGfe.h"
#include "Engine/World.h"

// Sets default values
AFactoryNaves::AFactoryNaves()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

}

// Called when the game starts or when spawned
void AFactoryNaves::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AFactoryNaves::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

ANaves* AFactoryNaves::CrearNave(UWorld* Mundo, ETipoNave TipoNave, FVector Posicion, FRotator Rotacion)
{
    // Si no hay mundo, cancelamos
    if (Mundo == nullptr) return nullptr;

    ANaves* NuevaNave = nullptr;

    FActorSpawnParameters SpawnParams;
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

    switch (TipoNave)
    {
    case ETipoNave::Basica:
        NuevaNave = Mundo->SpawnActor<ANaveBasica>(ANaveBasica::StaticClass(), Posicion, Rotacion, SpawnParams);
        break;

    case ETipoNave::Rapida:
        NuevaNave = Mundo->SpawnActor<ANaveRapida>(ANaveRapida::StaticClass(), Posicion, Rotacion, SpawnParams);
        break;

    case ETipoNave::Jefe:
        NuevaNave = Mundo->SpawnActor<ANaveGfe>(ANaveGfe::StaticClass(), Posicion, Rotacion, SpawnParams);
        break;
    }

    return NuevaNave;
}

