// Fill out your copyright notice in the Description page of Project Settings.


#include "TestGFWorldSubsystem.h"

#include "SMInstance.h"
#include "TestGFPrimaryDataAsset.h"
#include "GameFeaturesSubsystem.h"
#include "Engine/AssetManager.h"


void UTestGFWorldSubsystem::OnWorldBeginPlay(UWorld& InWorld)
{
	Super::OnWorldBeginPlay(InWorld);

	// Manual Activation (If the plugin is dynamic) If you must load it manually, you must stay inside the callback:
	// When ExplicitlyLoaded = true
	
	// FString PluginURL;
	// if (UGameFeaturesSubsystem::Get().GetPluginURLByName(TEXT("TestGFPlugin"), PluginURL))
	// {
	// 	UGameFeaturesSubsystem::Get().LoadAndActivateGameFeaturePlugin(PluginURL, 
	// 		FGameFeaturePluginLoadComplete::CreateLambda([this](const UE::GameFeatures::FResult& Result)
	// 	{
	// 		// IMPORTANT: Only initialize AFTER the plugin is active.
	// 		// This ensures the Asset Manager has finished its internal scan of the plugin content.
	// 		InitializeMapData();
	// 	}));
	// }
	
	InitializeMapData();
}

void UTestGFWorldSubsystem::InitializeMapData()
{
	UAssetManager& AssetManager = UAssetManager::Get();
	FPrimaryAssetType MapDataType = FPrimaryAssetType(TEXT("TestGFPrimaryDataAsset"));

	TArray<FPrimaryAssetId> AssetIdList;
	// This populates the list with all IDs of this type known to the manager
	AssetManager.GetPrimaryAssetIdList(MapDataType, AssetIdList);

	if (AssetIdList.Num() == 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("InitializeMapData: No Asset IDs found for type %s."), *MapDataType.ToString());
		return;
	}

	// Use LoadPrimaryAssets to ensure they are all in memory. 
	// The second parameter is an empty array of Bundles (load all).
	AssetManager.LoadPrimaryAssets(AssetIdList, TArray<FName>(),
	                               FStreamableDelegate::CreateUObject(this, &UTestGFWorldSubsystem::OnMapDataLoaded));
}

void UTestGFWorldSubsystem::OnMapDataLoaded()
{
	UAssetManager& AssetManager = UAssetManager::Get();
	FPrimaryAssetType MapDataType = FPrimaryAssetType(TEXT("TestGFPrimaryDataAsset"));

	TArray<FPrimaryAssetId> AssetIdList;
	AssetManager.GetPrimaryAssetIdList(MapDataType, AssetIdList);

	for (const FPrimaryAssetId& AssetId : AssetIdList)
	{
		// In UE 5.1, we manually retrieve the UObject associated with the ID.
		// Since this is called from the LoadPrimaryAssets callback, 
		// GetPrimaryAssetObject will return the valid pointer.
		UObject* AssetObj = AssetManager.GetPrimaryAssetObject(AssetId);

		if (UTestGFPrimaryDataAsset* MapAsset = Cast<UTestGFPrimaryDataAsset>(AssetObj))
		{
			for (const FMapData& Data : MapAsset->MapData)
			{
				// Safety check: Soft pointers might need to be checked if they are resolved
				FString LevelName = Data.Level.GetAssetName();
				FString SeqName = Data.LevelSequence.GetAssetName();

				UE_LOG(LogTemp, Log, TEXT("MapData Found: Level (%s), Sequence (%s)"), *LevelName, *SeqName);
			}
		}
	}
}

// This may work later than 5.1
// void UTestGFWorldSubsystem::OnMapDataLoaded()
// {
// 	UAssetManager& AssetManager = UAssetManager::Get();
// 	FPrimaryAssetType MapDataType = FPrimaryAssetType(TEXT("TestGFPrimaryDataAsset"));
// 	    
// 	TArray<UObject*> LoadedAssets;
// 	AssetManager.GetLoadedPrimaryAssetsWithType(MapDataType, LoadedAssets);
// 	 
// 	for (UObject* Obj : LoadedAssets)
// 	{
// 		if (UTestGFPrimaryDataAsset* MapAsset = Cast<UTestGFPrimaryDataAsset>(Obj))
// 		{
// 			for (const FMapData& Data : MapAsset->MapData)
// 			{
// 				// Note: GetAssetName() works on Soft Pointers even if the asset isn't loaded yet.
// 				UE_LOG(LogTemp, Log, TEXT("MapData: Level (%s), Sequence (%s)"), 
// 					*Data.Level.GetAssetName(), *Data.LevelSequence.GetAssetName());
// 			}
// 		}
// 	}
// }