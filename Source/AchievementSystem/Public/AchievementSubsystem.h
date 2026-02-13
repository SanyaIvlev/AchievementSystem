// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AchievementInfo.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "AchievementSubsystem.generated.h"



UCLASS()
class ACHIEVEMENTSYSTEM_API UAchievementSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TArray<UAchievementInfo*> AllAchievements;
	
	UAchievementSubsystem();
	
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	
};
