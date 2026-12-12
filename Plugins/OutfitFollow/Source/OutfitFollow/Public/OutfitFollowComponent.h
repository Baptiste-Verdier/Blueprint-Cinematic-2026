#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "OutfitFollowComponent.generated.h"

class USkeletalMeshComponent;

/**
 * Makes outfit skeletal meshes on the same actor follow the body mesh (leader pose).
 * Works in the editor viewport and Sequencer as well as at runtime, because it is applied on register.
 * Add it to a character blueprint and leave Followers empty to drive every skeletal mesh except the leader
 * and the excluded ones (the face is excluded by default, it copies the body pose in its own post-process).
 */
UCLASS(ClassGroup = (Animation), meta = (BlueprintSpawnableComponent, DisplayName = "Outfit Follow"))
class OUTFITFOLLOW_API UOutfitFollowComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UOutfitFollowComponent();

	/** Name of the skeletal mesh component the outfits follow. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Outfit Follow")
	FName LeaderComponentName = TEXT("Body");

	/** Components that follow the leader. Empty = every other skeletal mesh component not in Excluded. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Outfit Follow")
	TArray<FName> Followers;

	/** Skeletal mesh components that are never driven (used when Followers is empty). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Outfit Follow")
	TArray<FName> Excluded;

	/** Re-apply the leader pose, e.g. after swapping an outfit mesh at runtime. */
	UFUNCTION(BlueprintCallable, Category = "Outfit Follow")
	void ApplyLeaderPose();

protected:
	virtual void OnRegister() override;
	virtual void BeginPlay() override;

#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif
};
