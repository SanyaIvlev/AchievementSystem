// Fill out your copyright notice in the Description page of Project Settings.

#include "EditorAchievementSubsystem.h"

#if WITH_EDITOR

#include "AchievementSubsystem.h"
#include "UAchievementRecord.h"
#include "Editor.h"

UAchievementSubsystem* UEditorAchievementSubsystem::GetAchievementSubsystem() const
{
	if (GEditor)
	{
		FWorldContext* PieWorldContext = GEditor->GetPIEWorldContext();

		UWorld* World = PieWorldContext->World();

		if (World == nullptr)
		{
			return nullptr;
		}

		UGameInstance* GameInstance = World->GetGameInstance();

		if (GameInstance == nullptr) 
		{
			return nullptr;
		}

		return GameInstance->GetSubsystem<UAchievementSubsystem>();
	}
	
	return nullptr;
}

void UEditorAchievementSubsystem::DisplayProgress(int ID) const
{
	UAchievementSubsystem* AchievementSubsystem = GetAchievementSubsystem();
	
	if (ID < 0 || ID >= AchievementSubsystem->AchievementsRecords.Num())
	{
		UE_LOG(LogTemp, Warning, TEXT("While display progress, Achievement with ID %d not found"), ID);
		return;
	}
	
	UAchievementRecord* Record = AchievementSubsystem->AchievementsRecords[ID];

	int CurrentProgress = Record->GetCurrentProgress();
	int TargetProgress = Record->GetTargetProgress();

	UE_LOG(LogTemp, Log, TEXT("Current progress: %d / Target progress: %d"), CurrentProgress, TargetProgress);
}

void UEditorAchievementSubsystem::ForceUnlockAchievement(int ID) const
{
	UAchievementSubsystem* AchievementSubsystem = GetAchievementSubsystem();
	
	if (ID < 0 || ID >= AchievementSubsystem->AchievementsRecords.Num())
	{
		UE_LOG(LogTemp, Warning, TEXT("While trying to unlock achievement, Achievement with ID %d not found"), ID);
		return;
	}
	
	AchievementSubsystem->UnlockAchievement(ID);
}

void UEditorAchievementSubsystem::ResetAllAchievements() const
{
	UAchievementSubsystem* AchievementSubsystem = GetAchievementSubsystem();
	
	for (UAchievementRecord* Record : AchievementSubsystem->AchievementsRecords)
	{
		Record->ResetProgress();
	}
}

bool UEditorAchievementSubsystem::ShouldCreateSubsystem(UObject* Outer) const
{
	return GIsEditor;
}

#endif
