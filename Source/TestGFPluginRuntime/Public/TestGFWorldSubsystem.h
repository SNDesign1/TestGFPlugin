// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "TestGFWorldSubsystem.generated.h"

/**
 * 
 */
UCLASS()
class TESTGFPLUGINRUNTIME_API UTestGFWorldSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()
	
	
public:
	virtual void OnWorldBeginPlay(UWorld& InWorld) override;
	// Call this when you need to process your map data
	UFUNCTION(BlueprintCallable, Category = "GameFeatures")
	void InitializeMapData();
	 
protected:
	UPROPERTY()
	TArray<UPrimaryDataAsset*> LoadedMapAssets;	
	
private:
	UFUNCTION()
	void OnMapDataLoaded();
};
