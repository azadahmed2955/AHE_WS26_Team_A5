// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2025.2 (64-bit)
// Tool Version Limit: 2025.11
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// Copyright 2022-2025 Advanced Micro Devices, Inc. All Rights Reserved.
// 
// ==============================================================
/***************************** Include Files *********************************/
#include "xcamera_ai.h"

/************************** Function Implementation *************************/
#ifndef __linux__
int XCamera_ai_CfgInitialize(XCamera_ai *InstancePtr, XCamera_ai_Config *ConfigPtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(ConfigPtr != NULL);

    InstancePtr->Ctrl_BaseAddress = ConfigPtr->Ctrl_BaseAddress;
    InstancePtr->IsReady = XIL_COMPONENT_IS_READY;

    return XST_SUCCESS;
}
#endif

void XCamera_ai_Start(XCamera_ai *InstancePtr) {
    u32 Data;

    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XCamera_ai_ReadReg(InstancePtr->Ctrl_BaseAddress, XCAMERA_AI_CTRL_ADDR_AP_CTRL) & 0x80;
    XCamera_ai_WriteReg(InstancePtr->Ctrl_BaseAddress, XCAMERA_AI_CTRL_ADDR_AP_CTRL, Data | 0x01);
}

u32 XCamera_ai_IsDone(XCamera_ai *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XCamera_ai_ReadReg(InstancePtr->Ctrl_BaseAddress, XCAMERA_AI_CTRL_ADDR_AP_CTRL);
    return (Data >> 1) & 0x1;
}

u32 XCamera_ai_IsIdle(XCamera_ai *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XCamera_ai_ReadReg(InstancePtr->Ctrl_BaseAddress, XCAMERA_AI_CTRL_ADDR_AP_CTRL);
    return (Data >> 2) & 0x1;
}

u32 XCamera_ai_IsReady(XCamera_ai *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XCamera_ai_ReadReg(InstancePtr->Ctrl_BaseAddress, XCAMERA_AI_CTRL_ADDR_AP_CTRL);
    // check ap_start to see if the pcore is ready for next input
    return !(Data & 0x1);
}

void XCamera_ai_EnableAutoRestart(XCamera_ai *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XCamera_ai_WriteReg(InstancePtr->Ctrl_BaseAddress, XCAMERA_AI_CTRL_ADDR_AP_CTRL, 0x80);
}

void XCamera_ai_DisableAutoRestart(XCamera_ai *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XCamera_ai_WriteReg(InstancePtr->Ctrl_BaseAddress, XCAMERA_AI_CTRL_ADDR_AP_CTRL, 0);
}

u32 XCamera_ai_Get_prediction(XCamera_ai *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XCamera_ai_ReadReg(InstancePtr->Ctrl_BaseAddress, XCAMERA_AI_CTRL_ADDR_PREDICTION_DATA);
    return Data;
}

u32 XCamera_ai_Get_prediction_vld(XCamera_ai *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XCamera_ai_ReadReg(InstancePtr->Ctrl_BaseAddress, XCAMERA_AI_CTRL_ADDR_PREDICTION_CTRL);
    return Data & 0x1;
}

u32 XCamera_ai_Get_confidence(XCamera_ai *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XCamera_ai_ReadReg(InstancePtr->Ctrl_BaseAddress, XCAMERA_AI_CTRL_ADDR_CONFIDENCE_DATA);
    return Data;
}

u32 XCamera_ai_Get_confidence_vld(XCamera_ai *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XCamera_ai_ReadReg(InstancePtr->Ctrl_BaseAddress, XCAMERA_AI_CTRL_ADDR_CONFIDENCE_CTRL);
    return Data & 0x1;
}

u32 XCamera_ai_Get_probabilities_BaseAddress(XCamera_ai *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Ctrl_BaseAddress + XCAMERA_AI_CTRL_ADDR_PROBABILITIES_BASE);
}

u32 XCamera_ai_Get_probabilities_HighAddress(XCamera_ai *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Ctrl_BaseAddress + XCAMERA_AI_CTRL_ADDR_PROBABILITIES_HIGH);
}

u32 XCamera_ai_Get_probabilities_TotalBytes(XCamera_ai *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (XCAMERA_AI_CTRL_ADDR_PROBABILITIES_HIGH - XCAMERA_AI_CTRL_ADDR_PROBABILITIES_BASE + 1);
}

u32 XCamera_ai_Get_probabilities_BitWidth(XCamera_ai *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XCAMERA_AI_CTRL_WIDTH_PROBABILITIES;
}

u32 XCamera_ai_Get_probabilities_Depth(XCamera_ai *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XCAMERA_AI_CTRL_DEPTH_PROBABILITIES;
}

u32 XCamera_ai_Write_probabilities_Words(XCamera_ai *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XCAMERA_AI_CTRL_ADDR_PROBABILITIES_HIGH - XCAMERA_AI_CTRL_ADDR_PROBABILITIES_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(int *)(InstancePtr->Ctrl_BaseAddress + XCAMERA_AI_CTRL_ADDR_PROBABILITIES_BASE + (offset + i)*4) = *(data + i);
    }
    return length;
}

u32 XCamera_ai_Read_probabilities_Words(XCamera_ai *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XCAMERA_AI_CTRL_ADDR_PROBABILITIES_HIGH - XCAMERA_AI_CTRL_ADDR_PROBABILITIES_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(int *)(InstancePtr->Ctrl_BaseAddress + XCAMERA_AI_CTRL_ADDR_PROBABILITIES_BASE + (offset + i)*4);
    }
    return length;
}

u32 XCamera_ai_Write_probabilities_Bytes(XCamera_ai *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XCAMERA_AI_CTRL_ADDR_PROBABILITIES_HIGH - XCAMERA_AI_CTRL_ADDR_PROBABILITIES_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(char *)(InstancePtr->Ctrl_BaseAddress + XCAMERA_AI_CTRL_ADDR_PROBABILITIES_BASE + offset + i) = *(data + i);
    }
    return length;
}

u32 XCamera_ai_Read_probabilities_Bytes(XCamera_ai *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XCAMERA_AI_CTRL_ADDR_PROBABILITIES_HIGH - XCAMERA_AI_CTRL_ADDR_PROBABILITIES_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(char *)(InstancePtr->Ctrl_BaseAddress + XCAMERA_AI_CTRL_ADDR_PROBABILITIES_BASE + offset + i);
    }
    return length;
}

u32 XCamera_ai_Get_features_BaseAddress(XCamera_ai *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Ctrl_BaseAddress + XCAMERA_AI_CTRL_ADDR_FEATURES_BASE);
}

u32 XCamera_ai_Get_features_HighAddress(XCamera_ai *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Ctrl_BaseAddress + XCAMERA_AI_CTRL_ADDR_FEATURES_HIGH);
}

u32 XCamera_ai_Get_features_TotalBytes(XCamera_ai *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (XCAMERA_AI_CTRL_ADDR_FEATURES_HIGH - XCAMERA_AI_CTRL_ADDR_FEATURES_BASE + 1);
}

u32 XCamera_ai_Get_features_BitWidth(XCamera_ai *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XCAMERA_AI_CTRL_WIDTH_FEATURES;
}

u32 XCamera_ai_Get_features_Depth(XCamera_ai *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XCAMERA_AI_CTRL_DEPTH_FEATURES;
}

u32 XCamera_ai_Write_features_Words(XCamera_ai *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XCAMERA_AI_CTRL_ADDR_FEATURES_HIGH - XCAMERA_AI_CTRL_ADDR_FEATURES_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(int *)(InstancePtr->Ctrl_BaseAddress + XCAMERA_AI_CTRL_ADDR_FEATURES_BASE + (offset + i)*4) = *(data + i);
    }
    return length;
}

u32 XCamera_ai_Read_features_Words(XCamera_ai *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XCAMERA_AI_CTRL_ADDR_FEATURES_HIGH - XCAMERA_AI_CTRL_ADDR_FEATURES_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(int *)(InstancePtr->Ctrl_BaseAddress + XCAMERA_AI_CTRL_ADDR_FEATURES_BASE + (offset + i)*4);
    }
    return length;
}

u32 XCamera_ai_Write_features_Bytes(XCamera_ai *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XCAMERA_AI_CTRL_ADDR_FEATURES_HIGH - XCAMERA_AI_CTRL_ADDR_FEATURES_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(char *)(InstancePtr->Ctrl_BaseAddress + XCAMERA_AI_CTRL_ADDR_FEATURES_BASE + offset + i) = *(data + i);
    }
    return length;
}

u32 XCamera_ai_Read_features_Bytes(XCamera_ai *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XCAMERA_AI_CTRL_ADDR_FEATURES_HIGH - XCAMERA_AI_CTRL_ADDR_FEATURES_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(char *)(InstancePtr->Ctrl_BaseAddress + XCAMERA_AI_CTRL_ADDR_FEATURES_BASE + offset + i);
    }
    return length;
}

void XCamera_ai_InterruptGlobalEnable(XCamera_ai *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XCamera_ai_WriteReg(InstancePtr->Ctrl_BaseAddress, XCAMERA_AI_CTRL_ADDR_GIE, 1);
}

void XCamera_ai_InterruptGlobalDisable(XCamera_ai *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XCamera_ai_WriteReg(InstancePtr->Ctrl_BaseAddress, XCAMERA_AI_CTRL_ADDR_GIE, 0);
}

void XCamera_ai_InterruptEnable(XCamera_ai *InstancePtr, u32 Mask) {
    u32 Register;

    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Register =  XCamera_ai_ReadReg(InstancePtr->Ctrl_BaseAddress, XCAMERA_AI_CTRL_ADDR_IER);
    XCamera_ai_WriteReg(InstancePtr->Ctrl_BaseAddress, XCAMERA_AI_CTRL_ADDR_IER, Register | Mask);
}

void XCamera_ai_InterruptDisable(XCamera_ai *InstancePtr, u32 Mask) {
    u32 Register;

    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Register =  XCamera_ai_ReadReg(InstancePtr->Ctrl_BaseAddress, XCAMERA_AI_CTRL_ADDR_IER);
    XCamera_ai_WriteReg(InstancePtr->Ctrl_BaseAddress, XCAMERA_AI_CTRL_ADDR_IER, Register & (~Mask));
}

void XCamera_ai_InterruptClear(XCamera_ai *InstancePtr, u32 Mask) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XCamera_ai_WriteReg(InstancePtr->Ctrl_BaseAddress, XCAMERA_AI_CTRL_ADDR_ISR, Mask);
}

u32 XCamera_ai_InterruptGetEnabled(XCamera_ai *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XCamera_ai_ReadReg(InstancePtr->Ctrl_BaseAddress, XCAMERA_AI_CTRL_ADDR_IER);
}

u32 XCamera_ai_InterruptGetStatus(XCamera_ai *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XCamera_ai_ReadReg(InstancePtr->Ctrl_BaseAddress, XCAMERA_AI_CTRL_ADDR_ISR);
}

