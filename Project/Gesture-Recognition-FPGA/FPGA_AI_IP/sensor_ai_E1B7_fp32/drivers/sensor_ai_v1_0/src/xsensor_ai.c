// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2025.2 (64-bit)
// Tool Version Limit: 2025.11
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// Copyright 2022-2025 Advanced Micro Devices, Inc. All Rights Reserved.
// 
// ==============================================================
/***************************** Include Files *********************************/
#include "xsensor_ai.h"

/************************** Function Implementation *************************/
#ifndef __linux__
int XSensor_ai_CfgInitialize(XSensor_ai *InstancePtr, XSensor_ai_Config *ConfigPtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(ConfigPtr != NULL);

    InstancePtr->Ctrl_BaseAddress = ConfigPtr->Ctrl_BaseAddress;
    InstancePtr->IsReady = XIL_COMPONENT_IS_READY;

    return XST_SUCCESS;
}
#endif

void XSensor_ai_Start(XSensor_ai *InstancePtr) {
    u32 Data;

    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XSensor_ai_ReadReg(InstancePtr->Ctrl_BaseAddress, XSENSOR_AI_CTRL_ADDR_AP_CTRL) & 0x80;
    XSensor_ai_WriteReg(InstancePtr->Ctrl_BaseAddress, XSENSOR_AI_CTRL_ADDR_AP_CTRL, Data | 0x01);
}

u32 XSensor_ai_IsDone(XSensor_ai *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XSensor_ai_ReadReg(InstancePtr->Ctrl_BaseAddress, XSENSOR_AI_CTRL_ADDR_AP_CTRL);
    return (Data >> 1) & 0x1;
}

u32 XSensor_ai_IsIdle(XSensor_ai *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XSensor_ai_ReadReg(InstancePtr->Ctrl_BaseAddress, XSENSOR_AI_CTRL_ADDR_AP_CTRL);
    return (Data >> 2) & 0x1;
}

u32 XSensor_ai_IsReady(XSensor_ai *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XSensor_ai_ReadReg(InstancePtr->Ctrl_BaseAddress, XSENSOR_AI_CTRL_ADDR_AP_CTRL);
    // check ap_start to see if the pcore is ready for next input
    return !(Data & 0x1);
}

void XSensor_ai_EnableAutoRestart(XSensor_ai *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XSensor_ai_WriteReg(InstancePtr->Ctrl_BaseAddress, XSENSOR_AI_CTRL_ADDR_AP_CTRL, 0x80);
}

void XSensor_ai_DisableAutoRestart(XSensor_ai *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XSensor_ai_WriteReg(InstancePtr->Ctrl_BaseAddress, XSENSOR_AI_CTRL_ADDR_AP_CTRL, 0);
}

u32 XSensor_ai_Get_prediction(XSensor_ai *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XSensor_ai_ReadReg(InstancePtr->Ctrl_BaseAddress, XSENSOR_AI_CTRL_ADDR_PREDICTION_DATA);
    return Data;
}

u32 XSensor_ai_Get_prediction_vld(XSensor_ai *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XSensor_ai_ReadReg(InstancePtr->Ctrl_BaseAddress, XSENSOR_AI_CTRL_ADDR_PREDICTION_CTRL);
    return Data & 0x1;
}

u32 XSensor_ai_Get_confidence(XSensor_ai *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XSensor_ai_ReadReg(InstancePtr->Ctrl_BaseAddress, XSENSOR_AI_CTRL_ADDR_CONFIDENCE_DATA);
    return Data;
}

u32 XSensor_ai_Get_confidence_vld(XSensor_ai *InstancePtr) {
    u32 Data;

    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Data = XSensor_ai_ReadReg(InstancePtr->Ctrl_BaseAddress, XSENSOR_AI_CTRL_ADDR_CONFIDENCE_CTRL);
    return Data & 0x1;
}

u32 XSensor_ai_Get_probabilities_BaseAddress(XSensor_ai *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Ctrl_BaseAddress + XSENSOR_AI_CTRL_ADDR_PROBABILITIES_BASE);
}

u32 XSensor_ai_Get_probabilities_HighAddress(XSensor_ai *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Ctrl_BaseAddress + XSENSOR_AI_CTRL_ADDR_PROBABILITIES_HIGH);
}

u32 XSensor_ai_Get_probabilities_TotalBytes(XSensor_ai *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (XSENSOR_AI_CTRL_ADDR_PROBABILITIES_HIGH - XSENSOR_AI_CTRL_ADDR_PROBABILITIES_BASE + 1);
}

u32 XSensor_ai_Get_probabilities_BitWidth(XSensor_ai *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XSENSOR_AI_CTRL_WIDTH_PROBABILITIES;
}

u32 XSensor_ai_Get_probabilities_Depth(XSensor_ai *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XSENSOR_AI_CTRL_DEPTH_PROBABILITIES;
}

u32 XSensor_ai_Write_probabilities_Words(XSensor_ai *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XSENSOR_AI_CTRL_ADDR_PROBABILITIES_HIGH - XSENSOR_AI_CTRL_ADDR_PROBABILITIES_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(int *)(InstancePtr->Ctrl_BaseAddress + XSENSOR_AI_CTRL_ADDR_PROBABILITIES_BASE + (offset + i)*4) = *(data + i);
    }
    return length;
}

u32 XSensor_ai_Read_probabilities_Words(XSensor_ai *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XSENSOR_AI_CTRL_ADDR_PROBABILITIES_HIGH - XSENSOR_AI_CTRL_ADDR_PROBABILITIES_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(int *)(InstancePtr->Ctrl_BaseAddress + XSENSOR_AI_CTRL_ADDR_PROBABILITIES_BASE + (offset + i)*4);
    }
    return length;
}

u32 XSensor_ai_Write_probabilities_Bytes(XSensor_ai *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XSENSOR_AI_CTRL_ADDR_PROBABILITIES_HIGH - XSENSOR_AI_CTRL_ADDR_PROBABILITIES_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(char *)(InstancePtr->Ctrl_BaseAddress + XSENSOR_AI_CTRL_ADDR_PROBABILITIES_BASE + offset + i) = *(data + i);
    }
    return length;
}

u32 XSensor_ai_Read_probabilities_Bytes(XSensor_ai *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XSENSOR_AI_CTRL_ADDR_PROBABILITIES_HIGH - XSENSOR_AI_CTRL_ADDR_PROBABILITIES_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(char *)(InstancePtr->Ctrl_BaseAddress + XSENSOR_AI_CTRL_ADDR_PROBABILITIES_BASE + offset + i);
    }
    return length;
}

u32 XSensor_ai_Get_features_BaseAddress(XSensor_ai *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Ctrl_BaseAddress + XSENSOR_AI_CTRL_ADDR_FEATURES_BASE);
}

u32 XSensor_ai_Get_features_HighAddress(XSensor_ai *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (InstancePtr->Ctrl_BaseAddress + XSENSOR_AI_CTRL_ADDR_FEATURES_HIGH);
}

u32 XSensor_ai_Get_features_TotalBytes(XSensor_ai *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return (XSENSOR_AI_CTRL_ADDR_FEATURES_HIGH - XSENSOR_AI_CTRL_ADDR_FEATURES_BASE + 1);
}

u32 XSensor_ai_Get_features_BitWidth(XSensor_ai *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XSENSOR_AI_CTRL_WIDTH_FEATURES;
}

u32 XSensor_ai_Get_features_Depth(XSensor_ai *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XSENSOR_AI_CTRL_DEPTH_FEATURES;
}

u32 XSensor_ai_Write_features_Words(XSensor_ai *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XSENSOR_AI_CTRL_ADDR_FEATURES_HIGH - XSENSOR_AI_CTRL_ADDR_FEATURES_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(int *)(InstancePtr->Ctrl_BaseAddress + XSENSOR_AI_CTRL_ADDR_FEATURES_BASE + (offset + i)*4) = *(data + i);
    }
    return length;
}

u32 XSensor_ai_Read_features_Words(XSensor_ai *InstancePtr, int offset, word_type *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length)*4 > (XSENSOR_AI_CTRL_ADDR_FEATURES_HIGH - XSENSOR_AI_CTRL_ADDR_FEATURES_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(int *)(InstancePtr->Ctrl_BaseAddress + XSENSOR_AI_CTRL_ADDR_FEATURES_BASE + (offset + i)*4);
    }
    return length;
}

u32 XSensor_ai_Write_features_Bytes(XSensor_ai *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XSENSOR_AI_CTRL_ADDR_FEATURES_HIGH - XSENSOR_AI_CTRL_ADDR_FEATURES_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(char *)(InstancePtr->Ctrl_BaseAddress + XSENSOR_AI_CTRL_ADDR_FEATURES_BASE + offset + i) = *(data + i);
    }
    return length;
}

u32 XSensor_ai_Read_features_Bytes(XSensor_ai *InstancePtr, int offset, char *data, int length) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr -> IsReady == XIL_COMPONENT_IS_READY);

    int i;

    if ((offset + length) > (XSENSOR_AI_CTRL_ADDR_FEATURES_HIGH - XSENSOR_AI_CTRL_ADDR_FEATURES_BASE + 1))
        return 0;

    for (i = 0; i < length; i++) {
        *(data + i) = *(char *)(InstancePtr->Ctrl_BaseAddress + XSENSOR_AI_CTRL_ADDR_FEATURES_BASE + offset + i);
    }
    return length;
}

void XSensor_ai_InterruptGlobalEnable(XSensor_ai *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XSensor_ai_WriteReg(InstancePtr->Ctrl_BaseAddress, XSENSOR_AI_CTRL_ADDR_GIE, 1);
}

void XSensor_ai_InterruptGlobalDisable(XSensor_ai *InstancePtr) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XSensor_ai_WriteReg(InstancePtr->Ctrl_BaseAddress, XSENSOR_AI_CTRL_ADDR_GIE, 0);
}

void XSensor_ai_InterruptEnable(XSensor_ai *InstancePtr, u32 Mask) {
    u32 Register;

    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Register =  XSensor_ai_ReadReg(InstancePtr->Ctrl_BaseAddress, XSENSOR_AI_CTRL_ADDR_IER);
    XSensor_ai_WriteReg(InstancePtr->Ctrl_BaseAddress, XSENSOR_AI_CTRL_ADDR_IER, Register | Mask);
}

void XSensor_ai_InterruptDisable(XSensor_ai *InstancePtr, u32 Mask) {
    u32 Register;

    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    Register =  XSensor_ai_ReadReg(InstancePtr->Ctrl_BaseAddress, XSENSOR_AI_CTRL_ADDR_IER);
    XSensor_ai_WriteReg(InstancePtr->Ctrl_BaseAddress, XSENSOR_AI_CTRL_ADDR_IER, Register & (~Mask));
}

void XSensor_ai_InterruptClear(XSensor_ai *InstancePtr, u32 Mask) {
    Xil_AssertVoid(InstancePtr != NULL);
    Xil_AssertVoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    XSensor_ai_WriteReg(InstancePtr->Ctrl_BaseAddress, XSENSOR_AI_CTRL_ADDR_ISR, Mask);
}

u32 XSensor_ai_InterruptGetEnabled(XSensor_ai *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XSensor_ai_ReadReg(InstancePtr->Ctrl_BaseAddress, XSENSOR_AI_CTRL_ADDR_IER);
}

u32 XSensor_ai_InterruptGetStatus(XSensor_ai *InstancePtr) {
    Xil_AssertNonvoid(InstancePtr != NULL);
    Xil_AssertNonvoid(InstancePtr->IsReady == XIL_COMPONENT_IS_READY);

    return XSensor_ai_ReadReg(InstancePtr->Ctrl_BaseAddress, XSENSOR_AI_CTRL_ADDR_ISR);
}

