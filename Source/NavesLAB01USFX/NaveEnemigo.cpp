// Fill out your copyright notice in the Description page of Project Settings.


#include "NaveEnemigo.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "Materials/Material.h"
#include "DrawDebugHelpers.h" // Nos permite dibujar líneas de prueba
#include "Bala.h"

// Sets default values
ANaveEnemigo::ANaveEnemigo()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	MallaNave = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaNave"));
	RootComponent = MallaNave;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaAsset(TEXT("StaticMesh'/Game/TwinStick/Meshes/TwinStickUFO.TwinStickUFO'"));

	if (MallaAsset.Succeeded())
	{
		MallaNave->SetStaticMesh(MallaAsset.Object);
	}
	//
	static ConstructorHelpers::FObjectFinder<UMaterial> MaterialBuscador(TEXT("Material'/Game/Materiales/Color.Color'"));

	if (MaterialBuscador.Succeeded())
	{
		// 2. Se lo aplicamos a la malla
		MallaNave->SetMaterial(0, MaterialBuscador.Object);
	}

	Velocidad = 300.0f;
	TiempoUltimoGiro = 0.0f;
	DistanciaVision = 1000.0f; // Ve a 10 metros de distancia
	CadenciaDisparo = 1.0f;    // Dispara 1 vez por segundo
	TiempoUltimoDisparo = 0.0f;
	Vida = 100.0f;
}

// Called when the game starts or when spawned
void ANaveEnemigo::BeginPlay()
{
	Super::BeginPlay();
	CambiarColor();
}

// Called every frame
void ANaveEnemigo::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	Moverse(DeltaTime);	
	BuscarAlJugador();
}

void ANaveEnemigo::CambiarColor()
{
	// 1. Convertimos el material en uno "Dinámico" que C++ pueda editar
	UMaterialInstanceDynamic* MaterialDinamico = MallaNave->CreateAndSetMaterialInstanceDynamic(0);

	if (MaterialDinamico)
	{
		// 2. Inyectamos el color ROJO a la variable "ColorBase" (¡Asegúrate que sea el mismo nombre en el editor!)
		MaterialDinamico->SetVectorParameterValue(TEXT("ColorBase"), FLinearColor::Blue);
	}
}

void ANaveEnemigo::Disparar()
{
	FVector PosicionArma = GetActorLocation() + (GetActorForwardVector() * 150.0f);
	FRotator RotacionArma = GetActorRotation();

	FActorSpawnParameters SpawnParams;
	SpawnParams.Owner = this; // Aquí le decimos a la bala quién es el Padre (vital para que funcione el paso anterior)
	SpawnParams.Instigator = GetInstigator();

	// NUEVA LÍNEA: Obligamos a Unreal a crear la bala pase lo que pase
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	// INVOCACIÓN PURA C++
	GetWorld()->SpawnActor<ABala>(ABala::StaticClass(), PosicionArma, RotacionArma, SpawnParams);
}

void ANaveEnemigo::Moverse(float DeltaTime)
{
	FVector Desplazamiento = GetActorForwardVector() * Velocidad * DeltaTime;

	FHitResult Hit;
	AddActorWorldOffset(Desplazamiento, true, &Hit);

	if (Hit.bBlockingHit)
	{
		// Preguntamos qué hora es en el mundo del juego
		float TiempoActual = GetWorld()->GetTimeSeconds();

		// ¿Ha pasado más de 0.5 segundos desde el último choque? (Tu tiempo de descanso)
		if (TiempoActual - TiempoUltimoGiro > 0.2f)
		{
			// TRUCO DE INGENIERO: Empujamos la nave 5 centímetros lejos de la pared para despegarla
			FVector EmpujonHaciaAtras = Hit.ImpactNormal * 5.0f;
			AddActorWorldOffset(EmpujonHaciaAtras, false);

			// Ahora sí, giramos con seguridad
			Girar90Grados();

			// Guardamos la nueva hora a la que chocamos
			TiempoUltimoGiro = TiempoActual;
		}
	}
}

void ANaveEnemigo::Girar90Grados()
{
	// Usamos un "booleano al azar" para decidir el sentido del giro
	// true = 90 grados (Derecha), false = -90 grados (Izquierda)
	float DireccionGiro = FMath::RandBool() ? 90.0f : -90.0f;

	// Aplicamos la rotación exacta en el eje Yaw (Z)
	AddActorLocalRotation(FRotator(0.0f, DireccionGiro, 0.0f));
}

void ANaveEnemigo::BuscarAlJugador()
{
	FVector Ojos = GetActorLocation();
	FVector FinDeVision = Ojos + (GetActorForwardVector() * DistanciaVision);

	FHitResult Hit;
	FCollisionQueryParams ParametrosRadar;
	ParametrosRadar.AddIgnoredActor(this);

	bool bVioAlgo = GetWorld()->LineTraceSingleByChannel(Hit, Ojos, FinDeVision, ECC_Pawn, ParametrosRadar);

	// El láser de prueba (déjalo para comprobar)
	DrawDebugLine(GetWorld(), Ojos, FinDeVision, FColor::Green, false, -1.0f, 0, 2.0f);

	if (bVioAlgo)
	{
		// CHIVATO: Imprime en pantalla el nombre de lo que tocó el láser
		if (GEngine)
		{
			GEngine->AddOnScreenDebugMessage(-1, 0.0f, FColor::Yellow, FString::Printf(TEXT("El láser tocó a: %s"), *Hit.GetActor()->GetName()));
		}

		// Obtenemos al jugador 1 del mundo
		AActor* Jugador = GetWorld()->GetFirstPlayerController()->GetPawn();

		// Verificamos si lo que tocó es el jugador
		if (Hit.GetActor() == Jugador)
		{
			float TiempoActual = GetWorld()->GetTimeSeconds();
			if (TiempoActual - TiempoUltimoDisparo > CadenciaDisparo)
			{
				Disparar();
				TiempoUltimoDisparo = TiempoActual;
			}
		}
	}
}

float ANaveEnemigo::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser)
{
	// --- ESCUDO FAMILIAR BASADO EN EL DUEÑO DE LA BALA ---

	// DamageCauser es el objeto físico que nos acaba de golpear (La Bala)
	if (DamageCauser != nullptr)
	{
		// Le preguntamos a la bala quién la creó
		AActor* Tirador = DamageCauser->GetOwner();

		// Si la bala tiene dueño, y ese dueño es un NaveEnemigo (Padre o Hijo)...
		if (Tirador != nullptr && Tirador->IsA(ANaveEnemigo::StaticClass()))
		{
			// ¡FUEGO AMIGO CONFIRMADO! Anulamos el daño.
			return 0.0f;
		}
	}

	// --- DAÑO REAL (Si la bala es tuya, o sea del Jugador) ---
	float DanioAplicado = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	Vida = Vida - DanioAplicado;

	// Opcional: Para que veas si la IA se lastima o no
	// if (GEngine) GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Yellow, FString::Printf(TEXT("Vida Enemigo: %f"), Vida));

	if (Vida <= 0.0f)
	{
		Destroy();
	}

	return DanioAplicado;
}