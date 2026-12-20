// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2025.2 (64-bit)
// Tool Version Limit: 2025.11
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// Copyright 2022-2025 Advanced Micro Devices, Inc. All Rights Reserved.
// 
// ==============================================================
#ifndef XCAMERA_AI_H
#define XCAMERA_AI_H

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
#include "xcamera_ai_hw.h"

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
} XCamera_ai_Config;
#endif

typedef struct {
    u64 Ctrl_BaseAddress;
    u32 IsReady;
} XCamera_ai;

typedef u32 word_type;

/***************** Macros (Inline Functions) Definitions *********************/
#ifndef __linux__
#define XCamera_ai_WriteReg(BaseAddress, RegOffset, Data) \
    Xil_Out32((BaseAddress) + (RegOffset), (u32)(Data))
#define XCamera_ai_ReadReg(BaseAddress, RegOffset) \
    Xil_In32((BaseAddress) + (RegOffset))
#else
#define XCamera_ai_WriteReg(BaseAddress, RegOffset, Data) \
    *(volatile u32*)((BaseAddress) + (RegOffset)) = (u32)(Data)
#define XCamera_ai_ReadReg(BaseAddress, RegOffset) \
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
int XCamera_ai_Initialize(XCamera_ai *InstancePtr, UINTPTR BaseAddress);
XCamera_ai_Config* XCamera_ai_LookupConfig(UINTPTR BaseAddress);
#else
int XCamera_ai_Initialize(XCamera_ai *InstancePtr, u16 DeviceId);
XCamera_ai_Config* XCamera_ai_LookupConfig(u16 DeviceId);
#endif
int XCamera_ai_CfgInitialize(XCamera_ai *InstancePtr, XCamera_ai_Config *ConfigPtr);
#else
int XCamera_ai_Initialize(XCamera_ai *InstancePtr, const char* InstanceName);
int XCamera_ai_Release(XCamera_ai *InstancePtr);
#endif

void XCamera_ai_Start(XCamera_ai *InstancePtr);
u32 XCamera_ai_IsDone(XCamera_ai *InstancePtr);
u32 XCamera_ai_IsIdle(XCamera_ai *InstancePtr);
u32 XCamera_ai_IsReady(XCamera_ai *InstancePtr);
void XCamera_ai_EnableAutoRestart(XCamera_ai *InstancePtr);
void XCamera_ai_DisableAutoRestart(XCamera_ai *InstancePtr);

u32 XCamera_ai_Get_prediction(XCamera_ai *InstancePtr);
u32 XCamera_ai_Get_prediction_vld(XCamera_ai *InstancePtr);
u32 XCamera_ai_Get_confidence(XCamera_ai *InstancePtr);
u32 XCamera_ai_Get_confidence_vld(XCamera_ai *InstancePtr);
u32 XCamera_ai_Get_probabilities_BaseAddress(XCamera_ai *InstancePtr);
u32 XCamera_ai_Get_probabilities_HighAddress(XCamera_ai *InstancePtr);
u32 XCamera_ai_Get_probabilities_TotalBytes(XCamera_ai *InstancePtr);
u32 XCamera_ai_Get_probabilities_BitWidth(XCamera_ai *InstancePtr);
u32 XCamera_ai_Get_probabilities_Depth(XCamera_ai *InstancePtr);
u32 XCamera_ai_Write_probabilities_Words(XCamera_ai *InstancePtr, int offset, word_type *data, int length);
u32 XCamera_ai_Read_probabilities_Words(XCamera_ai *InstancePtr, int offset, word_type *data, int length);
u32 XCamera_ai_Write_probabilities_Bytes(XCamera_ai *InstancePtr, int offset, char *data, int length);
u32 XCamera_ai_Read_probabilities_Bytes(XCamera_ai *InstancePtr, int offset, char *data, int length);
u32 XCamera_ai_Get_features_BaseAddress(XCamera_ai *InstancePtr);
u32 XCamera_ai_Get_features_HighAddress(XCamera_ai *InstancePtr);
u32 XCamera_ai_Get_features_TotalBytes(XCamera_ai *InstancePtr);
u32 XCamera_ai_Get_features_BitWidth(XCamera_ai *InstancePtr);
u32 XCamera_ai_Get_features_Depth(XCamera_ai *InstancePtr);
u32 XCamera_ai_Write_features_Words(XCamera_ai *InstancePtr, int offset, word_type *data, int length);
u32 XCamera_ai_Read_features_Words(XCamera_ai *InstancePtr, int offset, word_type *data, int length);
u32 XCamera_ai_Write_features_Bytes(XCamera_ai *InstancePtr, int offset, char *data, int length);
u32 XCamera_ai_Read_features_Bytes(XCamera_ai *InstancePtr, int offset, char *data, int length);

void XCamera_ai_InterruptGlobalEnable(XCamera_ai *InstancePtr);
void XCamera_ai_InterruptGlobalDisable(XCamera_ai *InstancePtr);
void XCamera_ai_InterruptEnable(XCamera_ai *InstancePtr, u32 Mask);
void XCamera_ai_InterruptDisable(XCamera_ai *InstancePtr, u32 Mask);
void XCamera_ai_InterruptClear(XCamera_ai *InstancePtr, u32 Mask);
u32 XCamera_ai_InterruptGetEnabled(XCamera_ai *InstancePtr);
u32 XCamera_ai_InterruptGetStatus(XCamera_ai *InstancePtr);

#ifdef __cplusplus
}
#endif

#endif
