// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "AchievementSubsystem.h"
#include "AchievementDisplay.generated.h"


class UImage;
class UProgressBar;
class UTextBlock;

UCLASS()
class ACHIEVEMENTSYSTEM_API UAchievementDisplay : public UUserWidget
{
	GENERATED_BODY()
	
protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UTextBlock* Name;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UTextBlock* Description;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UProgressBar* ProgressBar;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UTextBlock* TargetProgressText;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite) 
	UImage* Icon;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UWidgetAnimation* ProgressAnimation;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite)
	UWidgetAnimation* UnlockAnimation;
	
private:
	UPROPERTY()
	UAchievementSubsystem* AchievementSubsystem;
	
	
	virtual void NativeConstruct() override;
	
	UFUNCTION(BlueprintCallable)
	void ShowProgress(TSoftObjectPtr<UAchievementInfo> AchievementInfo, int32 Progress);
	
	UFUNCTION(BlueprintCallable)
	void ShowUnlockedAchievement(TSoftObjectPtr<UAchievementInfo> AchievementInfo);
	
	virtual void NativeDestruct() override;
};
