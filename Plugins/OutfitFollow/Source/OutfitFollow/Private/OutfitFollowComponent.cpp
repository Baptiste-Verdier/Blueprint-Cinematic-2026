#include "OutfitFollowComponent.h"

#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/Actor.h"

UOutfitFollowComponent::UOutfitFollowComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
	bAutoActivate = true;
	Excluded.Add(TEXT("Face"));
}

void UOutfitFollowComponent::ApplyLeaderPose()
{
	AActor* Owner = GetOwner();
	if (!Owner)
	{
		return;
	}

	TArray<USkeletalMeshComponent*> Meshes;
	Owner->GetComponents<USkeletalMeshComponent>(Meshes);

	USkeletalMeshComponent* Leader = nullptr;
	for (USkeletalMeshComponent* Mesh : Meshes)
	{
		if (Mesh && Mesh->GetFName() == LeaderComponentName)
		{
			Leader = Mesh;
			break;
		}
	}
	if (!Leader)
	{
		return;
	}

	for (USkeletalMeshComponent* Mesh : Meshes)
	{
		if (!Mesh || Mesh == Leader)
		{
			continue;
		}
		const FName Name = Mesh->GetFName();
		const bool bDrive = Followers.Num() > 0 ? Followers.Contains(Name) : !Excluded.Contains(Name);
		if (bDrive)
		{
			Mesh->SetLeaderPoseComponent(Leader, /*bForceUpdate*/ true);
		}
	}
}

void UOutfitFollowComponent::OnRegister()
{
	Super::OnRegister();
	ApplyLeaderPose();
}

void UOutfitFollowComponent::BeginPlay()
{
	Super::BeginPlay();
	// Runs after the other components began play, so it wins over anything that reset the leader pose.
	ApplyLeaderPose();
}

#if WITH_EDITOR
void UOutfitFollowComponent::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);
	ApplyLeaderPose();
}
#endif
