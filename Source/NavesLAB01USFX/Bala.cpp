// Fill out your copyright notice in the Description page of Project Settings.


#include "Bala.h"
#include "Components/StaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h" // ¡Librería vital para aplicar daño!

// Sets default values
ABala::ABala()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	MallaBala = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaBala"));
	RootComponent = MallaBala;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> MallaAsset(TEXT("StaticMesh'/Game/StarterContent/Shapes/Shape_Sphere.Shape_Sphere'"));

	if (MallaAsset.Succeeded())
	{
		MallaBala->SetStaticMesh(MallaAsset.Object);
		MallaBala->SetWorldScale3D(FVector(0.2f, 0.2f, 0.2f)); // La hacemos del tamaño de una bala
	}
	//
	// 2. CONFIGURAMOS EL CHOQUE
	// Le decimos al código: "Cuando MallaBala choque, ejecuta la función AlChocar"
	MallaBala->SetCollisionProfileName(TEXT("BlockAll"));
	MallaBala->OnComponentHit.AddDynamic(this, &ABala::AlChocar);

	// 3. EL MOTOR DE LA BALA (Movimiento)
	MovimientoBala = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("MovimientoBala"));
	MovimientoBala->UpdatedComponent = MallaBala;
	MovimientoBala->InitialSpeed = 1500.0f;     // Velocidad de salida
	MovimientoBala->MaxSpeed = 1500.0f;
	MovimientoBala->bRotationFollowsVelocity = true;
	MovimientoBala->bShouldBounce = false;      // Es un láser/plasma, no rebota
	MovimientoBala->ProjectileGravityScale = 0.0f; // Sin gravedad, va en línea recta

	// 4. AUTODESTRUCCIÓN
	// Si la bala se pierde en el vacío infinito, se destruye sola a los 3 segundos para no gastar RAM
	InitialLifeSpan = 3.0f;
}

// Called when the game starts or when spawned
void ABala::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ABala::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ABala::AlChocar(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	// Si tocamos algo válido, que no somos nosotros mismos, ni quien nos disparó...
	if ((OtherActor != nullptr) && (OtherActor != this) && (OtherActor != GetOwner()) && (OtherComp != nullptr))
	{
		// MAGIA AQUÍ: Le aplicamos 50 puntos de daño a lo que sea que hayamos tocado
		UGameplayStatics::ApplyDamage(
			OtherActor,             // ¿A quién le duele? (A lo que chocamos)
			50.0f,                  // ¿Cuánto le duele? (2 balas matarán a la nave de 100 de vida)
			GetInstigatorController(), // ¿Quién apretó el gatillo?
			this,                   // ¿Qué objeto físico causó el daño? (Esta bala)
			UDamageType::StaticClass() // Tipo de daño (Normal)
		);

		// Después de hacer daño, la bala explota
		Destroy();
	}
}
