#include "MuroMovible.h"

AMuroMovible::AMuroMovible()
{
	// 1. OBLIGATORIO: El muro necesita pensar en cada frame para moverse
	PrimaryActorTick.bCanEverTick = true;

	// 2. ¿Cuánto va a subir? (300 unidades = 3 metros)
	AlturaElevacion = 200.0f;
}

void AMuroMovible::BeginPlay()
{
	Super::BeginPlay();

	PosicionInicial = GetActorLocation();
	PosicionObjetivo = PosicionInicial; // Al nacer, su objetivo es quedarse quieto

	// decimos que se ejecute el metodo cada 2 segundos y se repita infinitamente (true)
	GetWorldTimerManager().SetTimer(TemporizadorMovimiento, this, &AMuroMovible::accionMuro, 2.0f, true);
}

void AMuroMovible::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	//aqui es donde el muro se mueve a la posicion objetivo pero no de golpe, si no con una velocidad de 3.0f
	FVector PosicionActual = GetActorLocation();
	FVector NuevaPosicion = FMath::VInterpTo(PosicionActual, PosicionObjetivo, DeltaTime, 3.0f);

	SetActorLocation(NuevaPosicion);
}

void AMuroMovible::accionMuro()
{
	// Solo tiene un trabajo: Cambiar el objetivo.

	// ¿Estamos abajo (o cerca de estarlo)?
	if (PosicionObjetivo == PosicionInicial)
	{
		// Si estábamos abajo, el nuevo objetivo es ARRIBA (Sumamos en Z)
		PosicionObjetivo = PosicionInicial + FVector(0.0f, 0.0f, AlturaElevacion);
	}
	else
	{
		// Si estábamos arriba, el nuevo objetivo es ABAJO
		PosicionObjetivo = PosicionInicial;
	}
}

void AMuroMovible::CambiarColor()
{
	// 1. Convertimos el material en uno "Dinámico" que C++ pueda editar
	UMaterialInstanceDynamic* MaterialDinamico = MallaMuro->CreateAndSetMaterialInstanceDynamic(0);

	if (MaterialDinamico)
	{
		// 2. Inyectamos el color ROJO a la variable "ColorBase" (¡Asegúrate que sea el mismo nombre en el editor!)
		MaterialDinamico->SetVectorParameterValue(TEXT("ColorBase"), FLinearColor::Green);
	}
}