// How to make a garment fit every MetaHuman: what no tool signature can say.

#pragma once

#include "CoreMinimal.h"
#include "ToolsetRegistry/AgentSkill.h"
#include "MeshForgeGarmentMetaHumanSkill.generated.h"

/** Native, so it is discovered automatically - no registration. Says nothing a tool description already says. */
UCLASS()
class MESHFORGEGARMENTMETAHUMANTOOLSET_API UMeshForgeGarmentMetaHumanSkill : public UAgentSkill
{
	GENERATED_BODY()

public:

	UMeshForgeGarmentMetaHumanSkill();
};
