#include "MeshForgeGarmentMetaHumanToolset.h"

#include "Editor.h"
#include "Interfaces/IPluginManager.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Modules/ModuleManager.h"
#include "MeshForgeGarmentMetaHumanSkill.h"

namespace
{
	UGarmentParametricOutfitSubsystem* Outfits()
	{
		return GEditor->GetEditorSubsystem<UGarmentParametricOutfitSubsystem>();
	}
}

FGarmentParametricOutfitResult UMeshForgeGarmentMetaHumanToolset::BuildParametricOutfit(const FGarmentParametricOutfitRequest& Request)
{
	FGarmentParametricOutfitResult Result = Outfits()->BuildParametricOutfit(Request);

	if (!Result.bSucceeded)
	{
		UKismetSystemLibrary::RaiseScriptError(FString::Join(Result.Problems, TEXT(" ")));
	}

	return Result;
}

FGarmentParametricOutfitResult UMeshForgeGarmentMetaHumanToolset::GetParametricOutfit(const FString& RecordPath)
{
	FGarmentParametricOutfitResult Result;
	const UGarmentParametricOutfit* Record = LoadObject<UGarmentParametricOutfit>(nullptr, *RecordPath);

	if (!Record)
	{
		UKismetSystemLibrary::RaiseScriptError(FString::Printf(TEXT("No parametric outfit at '%s'. Build Parametric Outfit returns the path of one."), *RecordPath));
		return Result;
	}

	Result.bSucceeded = true;
	Result.RecordPath = Record->GetPathName();
	Result.MeshPath = Record->Mesh.ToSoftObjectPath().ToString();
	Result.OutfitPath = Record->Outfit.ToSoftObjectPath().ToString();
	Result.WardrobeItemPath = Record->WardrobeItem.ToSoftObjectPath().ToString();
	Result.Checks = Record->Checks;
	Result.Cast = Record->Cast;
	return Result;
}

FGarmentOutfitAssets UMeshForgeGarmentMetaHumanToolset::MakeOutfitFromGarment(const FString& GarmentMeshPath, const FString& CharacterPath, const FString& OutputFolder, const FString& Name)
{
	FGarmentOutfitAssets Result = Outfits()->MakeOutfitFromGarment(GarmentMeshPath, CharacterPath, OutputFolder, Name);

	if (!Result.bSucceeded)
	{
		UKismetSystemLibrary::RaiseScriptError(FString::Join(Result.Problems, TEXT(" ")));
	}

	return Result;
}

void UMeshForgeGarmentMetaHumanToolset::WearWardrobeItem(const FString& CharacterPath, const FString& WardrobeItemPath)
{
	const FString Problem = Outfits()->WearWardrobeItem(CharacterPath, WardrobeItemPath);

	if (!Problem.IsEmpty())
	{
		UKismetSystemLibrary::RaiseScriptError(Problem + TEXT(" Make Outfit From Garment returns a wardrobe item's path."));
	}
}

TArray<FGarmentBodyAxis> UMeshForgeGarmentMetaHumanToolset::GetDefaultAxes()
{
	return UGarmentParametricOutfitSubsystem::DefaultAxes();
}

UMeshForgeGarmentMetaHumanSkill::UMeshForgeGarmentMetaHumanSkill()
{
	Description = TEXT("Making one wrapped garment fit every MetaHuman: what to wrap, which bodies need more, and the traps.");
	Instructions = TEXT(
		"One wrap is enough to start. Wrap the garment on one character, skin it, and build: Epic's resize makes every other "
		"body, the same way Fab outfits work. Read the checks before anything else. Around a centimetre worst on the far "
		"bodies is what a good garment gives. Only wrap again if a check says so, or a look at it does.\n\n"
		"The morphs describe bodies made with the sliders. A rigged character can hold shape the sliders do not describe, "
		"so put your real cast in the request: each one that misses gets an extra morph. They cost about a megabyte each.\n\n"
		"Numbers cannot see a bad-looking fit. Look at it in play, on the heaviest and the smallest body, running. "
		"A grey garment means a material lacks the morph target usage, and the build should have set that, so report it.\n\n"
		"Assembling a new body from a rigged character needs its body rig cleared first, or assembly quietly rebuilds the "
		"old body. Its face rig stays, so its own assembled outfit keeps the old head height: do not measure against that at "
		"the head. Assembly needs the live editor; it fails headless. The build itself runs headless, and that is the place "
		"to run it, because it blocks the editor for minutes and moving a slider dirties a character.");
}

class FMeshForgeGarmentMetaHumanToolsetModule : public IModuleInterface
{
public:

	virtual void StartupModule() override
	{
		if (UToolsetRegistry::IsAvailable() && !UToolsetRegistry::IsToolsetClassRegistered(UMeshForgeGarmentMetaHumanToolset::StaticClass()))
		{
			UToolsetRegistry::RegisterToolsetClass(UMeshForgeGarmentMetaHumanToolset::StaticClass());
			bRegistered = true;
		}
	}

	virtual void ShutdownModule() override
	{
		if (bRegistered && UToolsetRegistry::IsAvailable())
		{
			UToolsetRegistry::UnregisterToolsetClass(UMeshForgeGarmentMetaHumanToolset::StaticClass());
		}

		bRegistered = false;
	}

private:

	bool bRegistered = false;
};

IMPLEMENT_MODULE(FMeshForgeGarmentMetaHumanToolsetModule, MeshForgeGarmentMetaHumanToolset)

FString UMeshForgeGarmentMetaHumanToolset::GetToolsetVersion() const
{
	// UE_PLUGIN_NAME is private to this module, so the body must live here and not in the header.
	const TSharedPtr<IPlugin> Plugin = IPluginManager::Get().FindPlugin(TEXT(UE_PLUGIN_NAME));
	return Plugin.IsValid() ? Plugin->GetDescriptor().VersionName : FString();
}
