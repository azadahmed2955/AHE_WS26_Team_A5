// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2025.2 (64-bit)
// Tool Version Limit: 2025.11
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// Copyright 2022-2025 Advanced Micro Devices, Inc. All Rights Reserved.
// 
// ==============================================================
#ifndef __linux__

#include "xstatus.h"
#ifdef SDT
#include "xparameters.h"
#endif
#include "xcamera_ai.h"

extern XCamera_ai_Config XCamera_ai_ConfigTable[];

#ifdef SDT
XCamera_ai_Config *XCamera_ai_LookupConfig(UINTPTR BaseAddress) {
	XCamera_ai_Config *ConfigPtr = NULL;

	int Index;

	for (Index = (u32)0x0; XCamera_ai_ConfigTable[Index].Name != NULL; Index++) {
		if (!BaseAddress || XCamera_ai_ConfigTable[Index].Ctrl_BaseAddress == BaseAddress) {
			ConfigPtr = &XCamera_ai_ConfigTable[Index];
			break;
		}
	}

	return ConfigPtr;
}

int XCamera_ai_Initialize(XCamera_ai *InstancePtr, UINTPTR BaseAddress) {
	XCamera_ai_Config *ConfigPtr;

	Xil_AssertNonvoid(InstancePtr != NULL);

	ConfigPtr = XCamera_ai_LookupConfig(BaseAddress);
	if (ConfigPtr == NULL) {
		InstancePtr->IsReady = 0;
		return (XST_DEVICE_NOT_FOUND);
	}

	return XCamera_ai_CfgInitialize(InstancePtr, ConfigPtr);
}
#else
XCamera_ai_Config *XCamera_ai_LookupConfig(u16 DeviceId) {
	XCamera_ai_Config *ConfigPtr = NULL;

	int Index;

	for (Index = 0; Index < XPAR_XCAMERA_AI_NUM_INSTANCES; Index++) {
		if (XCamera_ai_ConfigTable[Index].DeviceId == DeviceId) {
			ConfigPtr = &XCamera_ai_ConfigTable[Index];
			break;
		}
	}

	return ConfigPtr;
}

int XCamera_ai_Initialize(XCamera_ai *InstancePtr, u16 DeviceId) {
	XCamera_ai_Config *ConfigPtr;

	Xil_AssertNonvoid(InstancePtr != NULL);

	ConfigPtr = XCamera_ai_LookupConfig(DeviceId);
	if (ConfigPtr == NULL) {
		InstancePtr->IsReady = 0;
		return (XST_DEVICE_NOT_FOUND);
	}

	return XCamera_ai_CfgInitialize(InstancePtr, ConfigPtr);
}
#endif

#endif

