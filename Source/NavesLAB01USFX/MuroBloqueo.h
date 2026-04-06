#pragma once

#include "CoreMinimal.h"
#include "Muro.h"
#include "MuroBloqueo.generated.h"

UCLASS()
class NAVESLAB01USFX_API AMuroBloqueo : public AMuro
{
	GENERATED_BODY()

public:
	AMuroBloqueo();

protected:
	virtual void BeginPlay() override;
	virtual void CambiarColor() override;
	virtual void accionMuro() override;

private:
	FTimerHandle TimerReubicacion;

	// Variables para conocer los límites del laberinto
	int32 MaxX;
	int32 MaxY;
	float TamanoCelda;

	// NUEVO: Para saber dónde empieza realmente el laberinto en el mundo
	FVector OrigenLaberinto;

	//void IntentarSalto();
	bool EsCasillaVacia(FVector Ubicacion);
};