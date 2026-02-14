// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "AchievementInfo.generated.h"

UENUM(BlueprintType)
enum class EAchievementType : uint8
{
	Counter,
	Boolean,
	Hidden
};


UCLASS()
class ACHIEVEMENTSYSTEM_API UAchievementInfo : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AchievementInfo")
	int32 ID;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AchievementInfo")
	FName DisplayName;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AchievementInfo")
	FText Description;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AchievementInfo")
	TSoftObjectPtr<UTexture2D> Icon;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AchievementInfo")
	int32 TargetValue;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AchievementInfo")
	EAchievementType Type;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AchievementInfo")
	bool bIsHidden;
};
