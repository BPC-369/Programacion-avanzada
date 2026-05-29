// Copyright Epic Games, Inc. All Rights Reserved.

#include "NavesUSFX2026GameMode.h"
#include "NavesUSFX2026Pawn.h"
#include "GeneradorLaberinto.h"
#include "Engine/World.h"
#include "Bloque.h"
#include "Bonus.h" // Agrega esta línea al inicio del archivo para incluir la definición completa de ABonus
#include "EnemigoAnimal.h"
#include "NaveBasica.h"
#include "NaveRapida.h"
#include "NaveGfe.h"
#include "FactoryNaves.h"
#include "FactoryTema.h"
#include "FactoryTemaEspacial.h"
#include "FactoryTemaTerrestre.h"
#include "Escenario.h"
#include "Obstaculo.h"


ANavesUSFX2026GameMode::ANavesUSFX2026GameMode()
{
	// set default pawn class to our character class
	DefaultPawnClass = ANavesUSFX2026Pawn::StaticClass();
    GeneradorLaberintoInstancia = CreateDefaultSubobject<AGeneradorLaberinto>(TEXT("GeneradorLaberinto"));

    //GeneradorLaberintoClass = AGeneradorLaberinto::StaticClass();

    TemaActual = ETemaJuego::Espacial;
}

void ANavesUSFX2026GameMode::BeginPlay()
{
	Super::BeginPlay();
	
	
    if (!GetWorld())
    {
        UE_LOG(LogTemp, Error, TEXT("GameMode: World no valido."));
        return;
    }

    /*
    if (!GeneradorLaberintoClass)
    {
        UE_LOG(LogTemp, Warning, TEXT("GameMode: LaberintoGeneradorClass no esta asignada."));
        return;
    }*/

    FVector PosicionSpawn = FVector::ZeroVector;
    FRotator RotacionSpawn = FRotator::ZeroRotator;

    /*FActorSpawnParameters SpawnParams;
    SpawnParams.Owner = this;
    SpawnParams.SpawnCollisionHandlingOverride =
        ESpawnActorCollisionHandlingMethod::AlwaysSpawn;*/

    GeneradorLaberintoInstancia = GetWorld()->SpawnActor<AGeneradorLaberinto>(
        AGeneradorLaberinto::StaticClass(),
        PosicionSpawn,
        RotacionSpawn);

    if (GeneradorLaberintoInstancia)
    {
        UE_LOG(LogTemp, Warning, TEXT("GameMode: ALaberintoGenerador creado correctamente."));
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("GameMode: No se pudo crear ALaberintoGenerador."));
    }
    //GeneradorLaberintoInstancia->CrearBloquesEnEscena();

    //GeneradorLaberintoInstancia->ClasificarBloquesPorSector();

    for(int i = 0; i < 30; i++)
    {
        ABonus* BonusActual = ABonus::GetInstancia(GetWorld());
        UE_LOG(LogTemp, Warning, TEXT("GameMode: Bloque %d en posicion (%f, %f, %f)"), i, BonusActual->GetActorLocation().X, BonusActual->GetActorLocation().Y, BonusActual->GetActorLocation().Z);
	}

	AEnemigoAnimal* EnemigoActual = GetWorld()->SpawnActor<AEnemigoAnimal>(
        AEnemigoAnimal::StaticClass(),
        FVector::ZeroVector,
        FRotator::ZeroRotator
    );
    GenerarEscenario();
    GenerarNaves();
}

void ANavesUSFX2026GameMode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ANavesUSFX2026GameMode::GenerarNaves() {
    UWorld* Mundo = GetWorld();
    if (Mundo != nullptr)
    {
        TMap<ETipoNave, int32> CantidadDeNaves;
        CantidadDeNaves.Add(ETipoNave::Basica, 5);
        CantidadDeNaves.Add(ETipoNave::Rapida, 3);
        CantidadDeNaves.Add(ETipoNave::Jefe, 1);

        float PosicionXActual = 1000.0f;
        float SeparacionY = 300.0f;
        float SeparacionX = 400.0f;

        for (const TPair<ETipoNave, int32>& Par : CantidadDeNaves)
        {
            ETipoNave TipoActual = Par.Key;
            int32 CantidadASpawnear = Par.Value;
            float PosicionYActual = -(CantidadASpawnear * SeparacionY) / 2.0f;

            for (int32 i = 0; i < CantidadASpawnear; i++)
            {
                FVector PosicionSpawn(PosicionXActual, PosicionYActual, 150.0f);

                // SPAWN DIRECTO: Llamamos a la función estática pasándole el Mundo
                AFactoryNaves::CrearNave(Mundo, TipoActual, PosicionSpawn, FRotator::ZeroRotator);

                PosicionYActual += SeparacionY;
            }
            PosicionXActual += SeparacionX;
        }
    }
}

void ANavesUSFX2026GameMode::GenerarEscenario()
{
    UWorld* Mundo = GetWorld();
    if (Mundo == nullptr) return;

    AFactoryTema* FabricaDelNivel = nullptr;

    switch (TemaActual)
    {
    case ETemaJuego::Espacial:
        FabricaDelNivel = Mundo->SpawnActor<AFactoryTemaEspacial>(AFactoryTemaEspacial::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator);
        if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 8.f, FColor::Green, TEXT("TEMA ACTIVO: Espacial"));
        break;

    case ETemaJuego::Terrestre:
        FabricaDelNivel = Mundo->SpawnActor<AFactoryTemaTerrestre>(AFactoryTemaTerrestre::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator);
        if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 8.f, FColor::Orange, TEXT("TEMA ACTIVO: Terrestre"));
        break;
    }

    // Una vez elegida la fábrica, el resto del código crea el mapa de forma idéntica
    if (FabricaDelNivel != nullptr)
    {
        // Spawnea el fondo (Plano espacial con estrellas o Plano terrestre)
        FabricaDelNivel->CrearEscenario(FVector(0.0f, 0.0f, 200.0f));

        // Spawnea los obstáculos (Asteroides o Edificios según la fábrica activa)
        FabricaDelNivel->CrearObstaculo(FVector(800.0f, 600.0f, 0.0f));
        FabricaDelNivel->CrearObstaculo(FVector(800.0f, -600.0f, 0.0f));
    }
}