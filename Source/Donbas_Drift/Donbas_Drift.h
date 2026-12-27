// Copyright Donbass Drift Team. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Modules/ModuleManager.h"

DONBAS_DRIFT_API DECLARE_LOG_CATEGORY_EXTERN(LogDonbassDrift, Log, All);

class FDonbasDriftModule : public FDefaultGameModuleImpl
{
public:
	virtual void StartupModule() override;
	virtual void ShutdownModule() override;
};
