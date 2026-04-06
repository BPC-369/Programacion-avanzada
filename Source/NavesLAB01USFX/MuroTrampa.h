// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Muro.h"
#include "MuroTrampa.generated.h"

/**
 * 
 */
UCLASS()
class NAVESLAB01USFX_API AMuroTrampa : public AMuro
{
	GENERATED_BODY()
	AMuroTrampa();

	UFUNCTION()
	void OnOverlapBegin(class UPrimitiveComponent* OverlappedComp, class AActor* OtherActor, class UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	//ubox component
	UPROPERTY();
	class UBoxComponent* box;
protected:
	virtual void CambiarColor() override;
	virtual void BeginPlay() override;
};
