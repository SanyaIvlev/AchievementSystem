// Fill out your copyright notice in the Description page of Project Settings.


#include "AchievementDisplay.h"

#include "AchievementSubsystem.h"
#include "Components/Image.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"

void UAchievementDisplay::NativeConstruct()
{
	Super::NativeConstruct();
	
	UGameInstance* GameInstance = GetGameInstance();
	AchievementSubsystem = GameInstance->GetSubsystem<UAchievementSubsystem>();
	
	AchievementSubsystem->OnAchievementUnlocked.AddDynamic(this, &UAchievementDisplay::ShowUnlockedAchievement);
	AchievementSubsystem->OnAchievementProgressUpdated.AddDynamic(this, &UAchievementDisplay::ShowProgress);
}

void UAchievementDisplay::ShowUnlockedAchievement(TSoftObjectPtr<UAchievementInfo> AchievementInfo)
{
	Name->SetText(FText::FromName(AchievementInfo->DisplayName));
	Description->SetText(AchievementInfo->Description);
	
	ProgressBar->SetPercent(1);
	
	TargetProgressText->SetText(FText::AsNumber(AchievementInfo->TargetValue));
	
	Icon->SetBrushFromSoftTexture(AchievementInfo->Icon);
	
	StopAllAnimations();
	PlayAnimation(UnlockAnimation);
}

void UAchievementDisplay::ShowProgress(TSoftObjectPtr<UAchievementInfo> AchievementInfo, int32 CurrentProgress)
{
	Name->SetText(FText::FromName(AchievementInfo->DisplayName));
	Description->SetText(AchievementInfo->Description);
	
	int32 TargetValue = AchievementInfo->TargetValue;
	
	if (AchievementInfo->TargetValue == 0)
	{
		UE_LOG(LogTemp, Error, TEXT("Achievement target value is 0"));
		TargetValue = 1;
	}
	
	float Percentage = static_cast<float>(CurrentProgress) / static_cast<float>(AchievementInfo->TargetValue);
	
	ProgressBar->SetPercent(Percentage);
	
	TargetProgressText->SetText(FText::AsNumber(TargetValue));
	
	Icon->SetBrushFromSoftTexture(AchievementInfo->Icon);
	
	StopAllAnimations();
	PlayAnimation(ProgressAnimation);
}

void UAchievementDisplay::NativeDestruct()
{
	Super::NativeDestruct();
	
	AchievementSubsystem->OnAchievementUnlocked.RemoveDynamic(this, &UAchievementDisplay::ShowUnlockedAchievement);
	AchievementSubsystem->OnAchievementProgressUpdated.RemoveDynamic(this, &UAchievementDisplay::ShowProgress);
}

