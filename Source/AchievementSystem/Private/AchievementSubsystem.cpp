// Fill out your copyright notice in the Description page of Project Settings.


#include "AchievementSubsystem.h"

#include "AchievementSubsystemSettings.h"

UAchievementSubsystem::UAchievementSubsystem()
{
	
	
}

void UAchievementSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	const UAchievementSubsystemSettings* AchievementSettings = GetDefault<UAchievementSubsystemSettings>();
	AllAchievements.Empty();
	
	for(const TSoftObjectPtr<UAchievementInfo>& SoftAchievementReference : AchievementSettings->ExistingAchievements)
	{
		UAchievementInfo* LoadedAchievement = SoftAchievementReference.LoadSynchronous();
		
		if (LoadedAchievement)
		{
			AllAchievements.Add(LoadedAchievement);
		}
	}
	
	UE_LOG(LogTemp, Warning, TEXT("Achievement Subsystem Initialized with achievements count: %d"), AllAchievements.Num());
}
