// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NaveEnemigo.h"
#include "NaveEnemigoDespistado.generated.h"

/**
 * 
 */
UCLASS()
class NAVESLAB01USFX_API ANaveEnemigoDespistado : public ANaveEnemigo
{
	GENERATED_BODY()
public:
	ANaveEnemigoDespistado();

protected:
	virtual void BeginPlay() override;

public:
	virtual void CambiarColor() override;
};
