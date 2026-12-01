// One wrapped garment into a parametric MetaHuman outfit, for agents.

#pragma once

#include "CoreMinimal.h"
#include "GarmentParametricOutfitSubsystem.h"
#include "ToolsetRegistry/UToolsetRegistry.h"
#include "MeshForgeGarmentMetaHumanToolset.generated.h"

/**
 * Make one wrapped garment into a parametric MetaHuman outfit, fit it to characters, and put it on them.
 *
 * Every function forwards to UGarmentParametricOutfitSubsystem and adds nothing. Deleting generated assets is
 * deliberately absent: an agent that can make an outfit should not also clear the wrap somebody spent time on.
 */
UCLASS(BlueprintType)
class MESHFORGEGARMENTMETAHUMANTOOLSET_API UMeshForgeGarmentMetaHumanToolset : public UToolsetDefinition
{
	GENERATED_BODY()

public:

	/** Read from this plugin's descriptor, so the number an agent is told is the number in the package. */
	virtual FString GetToolsetVersion() const override;

	/**
	 * Make a wrapped garment into one mesh that fits every body made with the sliders, with its outfit and wardrobe item.
	 *
	 * Blocks the editor for a few minutes: about 3 seconds per body, and the outfit itself about 40. Read the checks in
	 * the result: each is how far the mesh lands from Epic's fit on a body the morphs were not made from.
	 *
	 * @param Request What to build. Leave Axes empty for height, fat, muscle and masculine/feminine.
	 * @return The assets made, the checks, and the morph weights each character in the cast has to set.
	 */
	UFUNCTION(meta = (AICallable), Category = "MeshForge Garment|MetaHuman")
	static FGarmentParametricOutfitResult BuildParametricOutfit(const FGarmentParametricOutfitRequest& Request);

	/**
	 * Read back what a build recorded: its axes, checks and what each character wears.
	 *
	 * @param RecordPath The GPO_ asset a build made.
	 */
	UFUNCTION(meta = (AICallable), Category = "MeshForge Garment|MetaHuman")
	static FGarmentParametricOutfitResult GetParametricOutfit(const FString& RecordPath);

	/**
	 * Make a wrapped garment into a resizable outfit and a wardrobe item only, with no morphs.
	 *
	 * @param GarmentMeshPath The skinned garment on the character's bones.
	 * @param CharacterPath The character it was wrapped to. Needs its face and body rigs.
	 * @param OutputFolder Where the four assets go.
	 * @param Name Their names: SKM_Source_<Name>, CA_<Name>, OA_<Name>, WI_<Name>.
	 */
	UFUNCTION(meta = (AICallable), Category = "MeshForge Garment|MetaHuman")
	static FGarmentOutfitAssets MakeOutfitFromGarment(const FString& GarmentMeshPath, const FString& CharacterPath, const FString& OutputFolder, const FString& Name);

	/**
	 * Put a wardrobe item on a character, replacing its outfit, so the character's next assembly fits it.
	 *
	 * Leaves the character unsaved. Save it with Asset Tools, or the change goes when the editor closes.
	 */
	UFUNCTION(meta = (AICallable), Category = "MeshForge Garment|MetaHuman")
	static void WearWardrobeItem(const FString& CharacterPath, const FString& WardrobeItemPath);

	/** The sliders a garment gets morphs for by default, to edit and pass back in a request. */
	UFUNCTION(meta = (AICallable), Category = "MeshForge Garment|MetaHuman")
	static TArray<FGarmentBodyAxis> GetDefaultAxes();
};
