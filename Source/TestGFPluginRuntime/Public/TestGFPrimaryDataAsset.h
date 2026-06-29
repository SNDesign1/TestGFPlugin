// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "TestGFPrimaryDataAsset.generated.h"

USTRUCT(BlueprintType)
struct FMapData
{
	GENERATED_BODY()	
	
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<UWorld> Level;
	
	UPROPERTY(EditAnywhere)
	TSoftObjectPtr<class ULevelSequence> LevelSequence;
	
	UPROPERTY(EditAnywhere)
	TSubclassOf<class USMInstance> SMInstance;
};

/**
 * 
 */
UCLASS()
class TESTGFPLUGINRUNTIME_API UTestGFPrimaryDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
	
	UTestGFPrimaryDataAsset()
	{ 
		// This is the allowed type, which is the FPrimaryAssetType
		AssetType = TEXT("TestGFPrimaryDataAsset");
	}

	// UObject interface
	virtual FPrimaryAssetId GetPrimaryAssetId() const override { return FPrimaryAssetId(AssetType, GetFName()); }
	// ~UObject interface

	/** The type of asset, in this example this value HAS to be specified in the constructor for each type(unless its abstract). */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category= "Primary Asset")
	FPrimaryAssetType AssetType;
	
	UPROPERTY(EditAnywhere)
	TArray<FMapData> MapData;
};
