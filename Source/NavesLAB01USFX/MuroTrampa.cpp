// Fill out your copyright notice in the Description page of Project Settings.

#include "MuroTrampa.h"
#include <Components/BoxComponent.h>
#include "Kismet/GameplayStatics.h" // ¡LIBRERÍA VITAL! Necesaria para poder hacer daño

AMuroTrampa::AMuroTrampa()
{
	box = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxComponent"));//crear ubox component
	box->SetupAttachment(RootComponent);//adjuntar a root component
	box->SetBoxExtent(FVector(50.0f, 50.0f, 100.0f));//ajustar tamaño del box
	box->SetCollisionProfileName("Trigger");//configurar colision para que sea un trigger
	box->OnComponentBeginOverlap.AddDynamic(this, &AMuroTrampa::OnOverlapBegin);//agregar evento de superposicion
	
}

void AMuroTrampa::OnOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	//if (OtherActor != nullptr && !OtherActor->IsA(AMuro::StaticClass())) {
	//	OtherActor->Destroy();
	//}
	UGameplayStatics::ApplyDamage(
		OtherActor,                 // ¿A quién le duele? (A la nave que lo tocó)
		25.0f,                      // ¿Cuánto daño hace por toque? (Ej: 25 de vida)
		nullptr,                    // Instigador (nadie apretó un gatillo)
		this,                       // ¿Qué causó el daño? (Esta trampa)
		UDamageType::StaticClass()  // Tipo de daño estándar
	);
}

void AMuroTrampa::CambiarColor()
{
	// 1. Convertimos el material en uno "Dinámico" que C++ pueda editar
	UMaterialInstanceDynamic* MaterialDinamico = MallaMuro->CreateAndSetMaterialInstanceDynamic(0);

	if (MaterialDinamico)
	{
		// 2. Inyectamos el color ROJO a la variable "ColorBase" (¡Asegúrate que sea el mismo nombre en el editor!)
		MaterialDinamico->SetVectorParameterValue(TEXT("ColorBase"), FLinearColor::Red);
	}
}

void AMuroTrampa::BeginPlay()
{
	Super::BeginPlay();
	CambiarColor();
}