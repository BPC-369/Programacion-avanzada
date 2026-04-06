// Fill out your copyright notice in the Description page of Project Settings.


#include "GeneradorLaberinto.h"
#include "UObject/ConstructorHelpers.h"
#include "Kismet/KismetMathLibrary.h" // Para el algoritmo aleatorio
#include "Muro.h"
#include "MuroTrampa.h"
#include "MuroMovible.h"
#include "MuroBloqueo.h"
#include "NaveEnemigo.h"
#include "NaveEnemigoDespistado.h"
#include "NaveEnemigoAtento.h"
	
// Sets default values
AGeneradorLaberinto::AGeneradorLaberinto()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	// Configuración de proporciones (Manipula estos números para cambiar el laberinto)
	// 1. Configuracion de variables
	FrecuenciaNormal = 55;
	FrecuenciaTrampa = 15;
	FrecuenciaMovible = 15;
	FrecuenciaBloqueo = 15;
	AnchoLaberinto = 15;
	LargoLaberinto = 15;
	TamanoCelda = 100.0f;
	//
	Ancho = 10.0f;
	Alto = 10.0f;

	// ASIGNACIÓN PURA EN C++ (Sin buscar rutas de texto)
	ClaseMuroNormal = AMuro::StaticClass();
	ClaseMuroTrampa = AMuroTrampa::StaticClass();
	ClaseMuroMovible = AMuroMovible::StaticClass();
	ClaseMuroBloqueo = AMuroBloqueo::StaticClass();

	ConfigurarContenedor();
}


// 4. LA IMPLEMENTACIÓN DE LA FUNCIÓN
void AGeneradorLaberinto::ConfigurarContenedor()
{
	// Vaciamos el contenedor por seguridad antes de llenarlo
	PoolDeMuros.Empty();

	// Si las clases existen, llenamos la "bolsa" con la cantidad de papeletas que dijimos
	if (ClaseMuroNormal)
	{
		for (int i = 0; i < FrecuenciaNormal; i++) { PoolDeMuros.Add(ClaseMuroNormal); }
	}
	if (ClaseMuroTrampa)
	{
		for (int i = 0; i < FrecuenciaTrampa; i++) { PoolDeMuros.Add(ClaseMuroTrampa); }
	}
	if (ClaseMuroMovible)
	{
		for (int i = 0; i < FrecuenciaMovible; i++) { PoolDeMuros.Add(ClaseMuroMovible); }
	}
	if (ClaseMuroBloqueo)
	{
		for (int i = 0; i < FrecuenciaBloqueo; i++) { PoolDeMuros.Add(ClaseMuroBloqueo); }
	}
}

void AGeneradorLaberinto::BeginPlay()
{
	Super::BeginPlay();

	if (PoolDeMuros.Num() == 0) return;

	// --- FASE 1: CREAR EL MAPA MENTAL ---
	// Para que el algoritmo matemático funcione, el laberinto SIEMPRE debe tener medidas impares.
	int32 Filas = (AnchoLaberinto % 2 == 0) ? AnchoLaberinto + 1 : AnchoLaberinto;
	int32 Columnas = (LargoLaberinto % 2 == 0) ? LargoLaberinto + 1 : LargoLaberinto;

	// Creamos una matriz 2D (Tabla) llena de Muros (El número 1 representa un muro, 0 es camino vacío)
	TArray<TArray<int32>> Mapa;
	for (int x = 0; x < Filas; x++)
	{
		TArray<int32> NuevaFila;
		NuevaFila.Init(1, Columnas); // Llena la fila con puros 1s
		Mapa.Add(NuevaFila);
	}

	// --- FASE 2: ALGORITMO DEL TOPO (Depth-First Search) ---
	TArray<FIntPoint> Pila; // La "memoria" del topo de por dónde ha pasado
	FIntPoint PosicionActual(1, 1); // El topo empieza a excavar en la coordenada 1,1
	Mapa[PosicionActual.X][PosicionActual.Y] = 0; // Excava el primer agujero
	Pila.Push(PosicionActual);

	// Las 4 direcciones hacia donde puede mirar el topo (Salta de a 2 bloques para dejar paredes)
	TArray<FIntPoint> Direcciones = { FIntPoint(0, 2), FIntPoint(0, -2), FIntPoint(2, 0), FIntPoint(-2, 0) };

	// Mientras el topo tenga lugares por donde regresar...
	while (Pila.Num() > 0)
	{
		PosicionActual = Pila.Last(); // Mira dónde está parado
		TArray<FIntPoint> VecinosValidos;

		// Revisa a su alrededor a ver si hay paredes enteras (1s) que pueda romper
		for (FIntPoint Dir : Direcciones)
		{
			FIntPoint Vecino = PosicionActual + Dir;

			// Si no se sale del mapa y la pared está intacta...
			if (Vecino.X > 0 && Vecino.X < Filas - 1 && Vecino.Y > 0 && Vecino.Y < Columnas - 1)
			{
				if (Mapa[Vecino.X][Vecino.Y] == 1)
				{
					VecinosValidos.Add(Vecino); // Es un lugar válido para excavar
				}
			}
		}

		if (VecinosValidos.Num() > 0)
		{
			// Elige un vecino válido al azar
			FIntPoint VecinoElegido = VecinosValidos[FMath::RandRange(0, VecinosValidos.Num() - 1)];

			// Rompe el muro que está justo en el medio de los dos
			int32 MedioX = PosicionActual.X + (VecinoElegido.X - PosicionActual.X) / 2;
			int32 MedioY = PosicionActual.Y + (VecinoElegido.Y - PosicionActual.Y) / 2;
			Mapa[MedioX][MedioY] = 0; // 0 = Camino abierto

			// Se mueve a la nueva posición y la marca como camino
			Mapa[VecinoElegido.X][VecinoElegido.Y] = 0;
			Pila.Push(VecinoElegido);
		}
		else
		{
			// Si no hay salida (callejón sin salida), da un paso atrás
			Pila.Pop();
		}
	}

	// --- FASE 3: ABRIR ENTRADA Y SALIDA ---
	// Rompemos un muro en la parte de abajo para entrar
	Mapa[0][1] = 0;

	// Rompemos un muro en la otra punta del mapa para que sea la meta
	Mapa[Filas - 1][Columnas - 2] = 0;

	// --- FASE 4: CONSTRUCCIÓN EN UNREAL (SPAWN) ---
	// Ahora que el plano está terminado, leemos la matriz y ponemos los modelos 3D
	for (int x = 0; x < Filas; x++)
	{
		for (int y = 0; y < Columnas; y++)
		{
			if (Mapa[x][y] == 1) // Solo spawnea si el plano dice "1" (Muro)
			{
				// Z siempre se mantiene rígida en 100.0f
				FVector Posicion = GetActorLocation() + FVector(x * TamanoCelda, y * TamanoCelda, 100.0f);

				int32 IndiceAzar = FMath::RandRange(0, PoolDeMuros.Num() - 1);
				TSubclassOf<AMuro> MuroSeleccionado = PoolDeMuros[IndiceAzar];

				if (MuroSeleccionado)
				{
					GetWorld()->SpawnActor<AMuro>(MuroSeleccionado, Posicion, FRotator::ZeroRotator);
				}
			}
		}
	}
	DesplegarEnemigos();
}

void AGeneradorLaberinto::DesplegarEnemigos()
{
	// 1. Replicamos la misma lógica del laberinto para saber el tamaño real
	int32 Filas = (AnchoLaberinto % 2 == 0) ? AnchoLaberinto + 1 : AnchoLaberinto;
	int32 Columnas = (LargoLaberinto % 2 == 0) ? LargoLaberinto + 1 : LargoLaberinto;

	FVector OrigenLaberinto = GetActorLocation();

	// 2. Usamos Filas y Columnas para encontrar las esquinas interiores exactas
	TArray<FIntPoint> CeldasEsquina;
	CeldasEsquina.Add(FIntPoint(1, 1));                         // Esquina superior izquierda
	CeldasEsquina.Add(FIntPoint(Filas - 2, 1));                 // Esquina superior derecha
	CeldasEsquina.Add(FIntPoint(1, Columnas - 2));              // Esquina inferior izquierda
	CeldasEsquina.Add(FIntPoint(Filas - 2, Columnas - 2));      // Esquina inferior derecha

	TArray<FVector> PosicionesReales;

	// 3. ¡Usamos TU TamanoCelda en lugar de TamanoBloque!
	for (FIntPoint Celda : CeldasEsquina)
	{
		// Multiplicamos por TamanoCelda exactamente igual que en el algoritmo de tus muros
		float MundoX = (Celda.X * TamanoCelda) + OrigenLaberinto.X;
		float MundoY = (Celda.Y * TamanoCelda) + OrigenLaberinto.Y;

		// Z en 175.0f está perfecto para que no rocen el piso
		PosicionesReales.Add(FVector(MundoX, MundoY, OrigenLaberinto.Z + 150.0f));
	}

	// 4. Mezclamos al azar
	for (int32 i = PosicionesReales.Num() - 1; i > 0; i--)
	{
		PosicionesReales.Swap(i, FMath::RandRange(0, i));
	}

	TArray<UClass*> Clases = { ANaveEnemigo::StaticClass(), ANaveEnemigoDespistado::StaticClass(), ANaveEnemigoAtento::StaticClass() };

	// 5. Spawneamos las 3 naves
	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	for (int32 i = 0; i < 3; i++)
	{
		GetWorld()->SpawnActor<AActor>(Clases[i], PosicionesReales[i], FRotator::ZeroRotator, SpawnParams);
	}
}