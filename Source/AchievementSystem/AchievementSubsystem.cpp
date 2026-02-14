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
	
	bEnableLogs = AchievementSettings->bEnableLogs;
	bEnableHiddenAchievements = AchievementSettings->bEnableHiddenAchievements;
	
	if (bEnableLogs)
	{
		UE_LOG(LogTemp, Warning, TEXT("Achievement Subsystem Initialized with achievements count: %d"), AchievementsRecords.Num());
		
		for (UAchievementRecord* Record : AchievementsRecords)
		{
			UE_LOG(LogTemp, Log, TEXT("Record created. Its target progress: %d"), Record->GetTargetProgress());
		}
	}
	
	
}

void UAchievementSubsystem::AddProgress(int32 ID, int32 Amount)
{
	if (ID < 0 || ID >= AchievementsRecords.Num())
	{
		return;
	}
	
	if (AchievementsRecords[ID] == nullptr)
	{
		return;
	}
	
	AchievementsRecords[ID]->AddProgress(Amount);
	
	const UAchievementSubsystemSettings* AchievementSettings = GetDefault<UAchievementSubsystemSettings>();
	const TArray<TSoftObjectPtr<UAchievementInfo>>& AllAchievementsInfo = AchievementSettings->ExistingAchievements;
	
	TSoftObjectPtr<UAchievementInfo> AchievementInfo;
		
	for (const TSoftObjectPtr<UAchievementInfo>& SoftAchievementReference : AllAchievementsInfo)
	{
		if (SoftAchievementReference->ID == ID)
		{
			AchievementInfo = SoftAchievementReference;
			break;
		}
	}
	
	if (!AchievementInfo.IsValid())
	{
		if (bEnableLogs)
		{
			UE_LOG(LogTemp, Error, TEXT("Achievement info with ID %d not found"), ID);
		}
	}
	
	bool bIsUnlocked = IsUnlocked(ID);
	
	if (bEnableLogs)
	{
		UE_LOG(LogTemp, Log, TEXT("Is unlocked with ID %d - %d") , ID, bIsUnlocked);
	}
	
	if (IsUnlocked(ID))
	{
		OnAchievementUnlocked.Broadcast(AchievementInfo);	
	}
	else if (!(AchievementInfo->Type == EAchievementType::Hidden && bEnableHiddenAchievements))
	{
		int32 CurrentProgress = AchievementsRecords[ID]->GetCurrentProgress();
		OnAchievementProgressUpdated.Broadcast(AchievementInfo, CurrentProgress);
	}
}

void UAchievementSubsystem::UnlockAchievement(int32 ID)
{
	UAchievementRecord* Record = AchievementsRecords[ID];
	
	Record->bIsUnlocked = true;
	AddProgress(ID, Record->GetTargetProgress());
}

bool UAchievementSubsystem::IsUnlocked(int32 ID)
{
	return AchievementsRecords[ID]->bIsUnlocked;
}

