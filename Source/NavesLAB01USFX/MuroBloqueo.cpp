#include "MuroBloqueo.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/GameplayStatics.h" // Vital para buscar el origen
#include "GeneradorLaberinto.h"     // Para leer la posición del generador
#include "NaveEnemigo.h"            // Para no aplastar enemigos
#include "GameFramework/Pawn.h"     // Para no aplastar al jugador

AMuroBloqueo::AMuroBloqueo()
{
	PrimaryActorTick.bCanEverTick = false;

	MaxX = 15;
	MaxY = 15;
	TamanoCelda = 100.0f;
}

void AMuroBloqueo::BeginPlay()
{
	Super::BeginPlay();

	// 1. Buscamos al Generador del Laberinto en el mundo para saber de dónde partir
	AActor* Generador = UGameplayStatics::GetActorOfClass(GetWorld(), AGeneradorLaberinto::StaticClass());
	if (Generador)
	{
		OrigenLaberinto = Generador->GetActorLocation();
	}
	else
	{
		OrigenLaberinto = FVector::ZeroVector;
	}

	// Iniciamos el ciclo de 5 segundos
	GetWorldTimerManager().SetTimer(TimerReubicacion, this, &AMuroBloqueo::accionMuro, 5.0f, true);
}

void AMuroBloqueo::accionMuro()
{
	bool bEncontroSitio = false;
	FVector NuevaUbicacion;
	int32 Intentos = 0;

	while (!bEncontroSitio && Intentos < 10)
	{
		int32 RandomX = FMath::RandRange(1, MaxX - 2);
		int32 RandomY = FMath::RandRange(1, MaxY - 2);

		// CORRECCIÓN: Multiplicamos y le SUMAMOS el origen del laberinto
		NuevaUbicacion = FVector(RandomX * TamanoCelda, RandomY * TamanoCelda, 0.0f) + OrigenLaberinto;
		NuevaUbicacion.Z = GetActorLocation().Z; // Mantiene su altura Z intacta

		if (EsCasillaVacia(NuevaUbicacion))
		{
			bEncontroSitio = true;
		}
		Intentos++;
	}

	if (bEncontroSitio)
	{
		SetActorLocation(NuevaUbicacion);
	}
}

bool AMuroBloqueo::EsCasillaVacia(FVector Ubicacion)
{
	FHitResult Hit;
	FVector Start = Ubicacion + FVector(0, 0, 500);
	FVector End = Ubicacion - FVector(0, 0, 500);

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(this);

	bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params);

	if (bHit)
	{
		AActor* ActorTocado = Hit.GetActor();

		// EL RADAR INTELIGENTE:
		// Solo nos asustamos si lo que tocamos es un Muro, un Enemigo o el Jugador.
		// Si es el suelo, lo ignoramos y decimos que está vacío.
		if (ActorTocado && (ActorTocado->IsA(AMuro::StaticClass()) ||
			ActorTocado->IsA(ANaveEnemigo::StaticClass()) ||
			ActorTocado->IsA(APawn::StaticClass())))
		{
			return false; // Casilla ocupada
		}
	}

	return true; // Casilla libre (o solo había suelo)
}

void AMuroBloqueo::CambiarColor()
{
	// Excelente adición. Recuerda que puedes llamar a esta función justo 
	// antes de hacer el SetActorLocation si quieres que parpadee.
	UMaterialInstanceDynamic* MaterialDinamico = MallaMuro->CreateAndSetMaterialInstanceDynamic(0);

	if (MaterialDinamico)
	{
		MaterialDinamico->SetVectorParameterValue(TEXT("ColorBase"), FLinearColor::White);
	}
}