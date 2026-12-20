// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2025.2 (64-bit)
// Tool Version Limit: 2025.11
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// Copyright 2022-2025 Advanced Micro Devices, Inc. All Rights Reserved.
// 
// ==============================================================
#ifndef XSENSOR_AI_H
#define XSENSOR_AI_H

#ifdef __cplusplus
extern "C" {
#endif

/***************************** Include Files *********************************/
#ifndef __linux__
#include "xil_types.h"
#include "xil_assert.h"
#include "xstatus.h"
#include "xil_io.h"
#else
#include <stdint.h>
#include <assert.h>
#include <dirent.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
#include <stddef.h>
#endif
#include "xsensor_ai_hw.h"

/**************************** Type Definitions ******************************/
#ifdef __linux__
typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
#else
typedef struct {
#ifdef SDT
    char *Name;
#else
    u16 DeviceId;
#endif
    u64 Ctrl_BaseAddress;
} XSensor_ai_Config;
#endif

typedef struct {
    u64 Ctrl_BaseAddress;
    u32 IsReady;
} XSensor_ai;

typedef u32 word_type;

/***************** Macros (Inline Functions) Definitions *********************/
#ifndef __linux__
#define XSensor_ai_WriteReg(BaseAddress, RegOffset, Data) \
    Xil_Out32((BaseAddress) + (RegOffset), (u32)(Data))
#define XSensor_ai_ReadReg(BaseAddress, RegOffset) \
    Xil_In32((BaseAddress) + (RegOffset))
#else
#define XSensor_ai_WriteReg(BaseAddress, RegOffset, Data) \
    *(volatile u32*)((BaseAddress) + (RegOffset)) = (u32)(Data)
#define XSensor_ai_ReadReg(BaseAddress, RegOffset) \
    *(volatile u32*)((BaseAddress) + (RegOffset))

#define Xil_AssertVoid(expr)    assert(expr)
#define Xil_AssertNonvoid(expr) assert(expr)

#define XST_SUCCESS             0
#define XST_DEVICE_NOT_FOUND    2
#define XST_OPEN_DEVICE_FAILED  3
#define XIL_COMPONENT_IS_READY  1
#endif

/************************** Function Prototypes *****************************/
#ifndef __linux__
#ifdef SDT
int XSensor_ai_Initialize(XSensor_ai *InstancePtr, UINTPTR BaseAddress);
XSensor_ai_Config* XSensor_ai_LookupConfig(UINTPTR BaseAddress);
#else
int XSensor_ai_Initialize(XSensor_ai *InstancePtr, u16 DeviceId);
XSensor_ai_Config* XSensor_ai_LookupConfig(u16 DeviceId);
#endif
int XSensor_ai_CfgInitialize(XSensor_ai *InstancePtr, XSensor_ai_Config *ConfigPtr);
#else
int XSensor_ai_Initialize(XSensor_ai *InstancePtr, const char* InstanceName);
int XSensor_ai_Release(XSensor_ai *InstancePtr);
#endif

void XSensor_ai_Start(XSensor_ai *InstancePtr);
u32 XSensor_ai_IsDone(XSensor_ai *InstancePtr);
u32 XSensor_ai_IsIdle(XSensor_ai *InstancePtr);
u32 XSensor_ai_IsReady(XSensor_ai *InstancePtr);
void XSensor_ai_EnableAutoRestart(XSensor_ai *InstancePtr);
void XSensor_ai_DisableAutoRestart(XSensor_ai *InstancePtr);

u32 XSensor_ai_Get_prediction(XSensor_ai *InstancePtr);
u32 XSensor_ai_Get_prediction_vld(XSensor_ai *InstancePtr);
u32 XSensor_ai_Get_confidence(XSensor_ai *InstancePtr);
u32 XSensor_ai_Get_confidence_vld(XSensor_ai *InstancePtr);
u32 XSensor_ai_Get_probabilities_BaseAddress(XSensor_ai *InstancePtr);
u32 XSensor_ai_Get_probabilities_HighAddress(XSensor_ai *InstancePtr);
u32 XSensor_ai_Get_probabilities_TotalBytes(XSensor_ai *InstancePtr);
u32 XSensor_ai_Get_probabilities_BitWidth(XSensor_ai *InstancePtr);
u32 XSensor_ai_Get_probabilities_Depth(XSensor_ai *InstancePtr);
u32 XSensor_ai_Write_probabilities_Words(XSensor_ai *InstancePtr, int offset, word_type *data, int length);
u32 XSensor_ai_Read_probabilities_Words(XSensor_ai *InstancePtr, int offset, word_type *data, int length);
u32 XSensor_ai_Write_probabilities_Bytes(XSensor_ai *InstancePtr, int offset, char *data, int length);
u32 XSensor_ai_Read_probabilities_Bytes(XSensor_ai *InstancePtr, int offset, char *data, int length);
u32 XSensor_ai_Get_features_BaseAddress(XSensor_ai *InstancePtr);
u32 XSensor_ai_Get_features_HighAddress(XSensor_ai *InstancePtr);
u32 XSensor_ai_Get_features_TotalBytes(XSensor_ai *InstancePtr);
u32 XSensor_ai_Get_features_BitWidth(XSensor_ai *InstancePtr);
u32 XSensor_ai_Get_features_Depth(XSensor_ai *InstancePtr);
u32 XSensor_ai_Write_features_Words(XSensor_ai *InstancePtr, int offset, word_type *data, int length);
u32 XSensor_ai_Read_features_Words(XSensor_ai *InstancePtr, int offset, word_type *data, int length);
u32 XSensor_ai_Write_features_Bytes(XSensor_ai *InstancePtr, int offset, char *data, int length);
u32 XSensor_ai_Read_features_Bytes(XSensor_ai *InstancePtr, int offset, char *data, int length);

void XSensor_ai_InterruptGlobalEnable(XSensor_ai *InstancePtr);
void XSensor_ai_InterruptGlobalDisable(XSensor_ai *InstancePtr);
void XSensor_ai_InterruptEnable(XSensor_ai *InstancePtr, u32 Mask);
void XSensor_ai_InterruptDisable(XSensor_ai *InstancePtr, u32 Mask);
void XSensor_ai_InterruptClear(XSensor_ai *InstancePtr, u32 Mask);
u32 XSensor_ai_InterruptGetEnabled(XSensor_ai *InstancePtr);
u32 XSensor_ai_InterruptGetStatus(XSensor_ai *InstancePtr);

#ifdef __cplusplus
}
#endif

#endif
