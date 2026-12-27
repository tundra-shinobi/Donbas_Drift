// Copyright Donbass Drift Team. All Rights Reserved.

#include "Core/DDGameInstance.h"
#include "Donbas_Drift.h"
#include "Systems/DDSettingProfileSubsystem.h"

void UDDGameInstance::Init()
{
	Super::Init();

	if (const UDDSettingProfileSubsystem* SettingSubsystem = GetSubsystem<UDDSettingProfileSubsystem>())
	{
		UE_LOG(
			LogDonbassDrift,
			Log,
			TEXT("UDDGameInstance initialized with Setting Profile: %s"),
			*DDStringTables::GetVariantFolderName(SettingSubsystem->GetActiveVariant())
		);
	}
}
