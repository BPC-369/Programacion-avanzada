// Fill out your copyright notice in the Description page of Project Settings.


#include "Muro.h"
#include "Materials/Material.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"

// Sets default values
AMuro::AMuro()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	MallaMuro = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaMuro"));
	RootComponent = MallaMuro;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaAsset(TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Cube.Shape_Cube'"));

	if (MallaAsset.Succeeded())
	{
		MallaMuro->SetStaticMesh(MallaAsset.Object);
	}
	static ConstructorHelpers::FObjectFinder<UMaterial> MaterialBuscador(TEXT("Material'/Game/Materiales/Color.Color'"));

	if (MaterialBuscador.Succeeded())
	{
		// 2. Se lo aplicamos a la malla
		MallaMuro->SetMaterial(0, MaterialBuscador.Object);
	}

}

// Called when the game starts or when spawned
void AMuro::BeginPlay()
{
	Super::BeginPlay();
	CambiarColor();
}

void AMuro::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AMuro::CambiarColor()
{
	// 1. Convertimos el material en uno "Dinámico" que C++ pueda editar
	UMaterialInstanceDynamic* MaterialDinamico = MallaMuro->CreateAndSetMaterialInstanceDynamic(0);

	if (MaterialDinamico)
	{
		// 2. Inyectamos el color ROJO a la variable "ColorBase" (¡Asegúrate que sea el mismo nombre en el editor!)
		MaterialDinamico->SetVectorParameterValue(TEXT("ColorBase"), FLinearColor::Black);
	}
}

void AMuro::accionMuro()
{

}