// Fill out your copyright notice in the Description page of Project Settings.


#include "AchievementSubsystem.h"

#include "AchievementSubsystemSettings.h"
#include "UAchievementRecord.h"

UAchievementSubsystem::UAchievementSubsystem()
{
	
	
}

void UAchievementSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	const UAchievementSubsystemSettings* AchievementSettings = GetDefault<UAchievementSubsystemSettings>();
	AchievementsRecords.SetNum(AchievementSettings->ExistingAchievements.Num());
	
	for(const TSoftObjectPtr<UAchievementInfo>& SoftAchievementReference : AchievementSettings->ExistingAchievements)
	{
		UAchievementInfo* LoadedAchievement = SoftAchievementReference.LoadSynchronous();
		
		if (LoadedAchievement != nullptr)
		{
			int32 Index = LoadedAchievement->ID;
			
			UAchievementRecord* Record = NewObject<UAchievementRecord>();
			Record->Initialize(LoadedAchievement->TargetValue);
			
			AchievementsRecords[Index] = Record;
		}
	}
	
	UE_LOG(LogTemp, Warning, TEXT("Achievement Subsystem Initialized with achievements count: %d"), AchievementsRecords.Num());
	
	for (UAchievementRecord* Record : AchievementsRecords)
	{
		UE_LOG(LogTemp, Log, TEXT("Record created. Its target progress: %d"), Record->GetTargetProgress());
	}
}
