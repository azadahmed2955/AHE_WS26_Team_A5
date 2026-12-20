// ==============================================================
// Vitis HLS - High-Level Synthesis from C, C++ and OpenCL v2025.2 (64-bit)
// Tool Version Limit: 2025.11
// Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
// Copyright 2022-2025 Advanced Micro Devices, Inc. All Rights Reserved.
// 
// ==============================================================
// CTRL
// 0x00 : Control signals
//        bit 0  - ap_start (Read/Write/COH)
//        bit 1  - ap_done (Read/COR)
//        bit 2  - ap_idle (Read)
//        bit 3  - ap_ready (Read/COR)
//        bit 7  - auto_restart (Read/Write)
//        bit 9  - interrupt (Read)
//        others - reserved
// 0x04 : Global Interrupt Enable Register
//        bit 0  - Global Interrupt Enable (Read/Write)
//        others - reserved
// 0x08 : IP Interrupt Enable Register (Read/Write)
//        bit 0 - enable ap_done interrupt (Read/Write)
//        bit 1 - enable ap_ready interrupt (Read/Write)
//        others - reserved
// 0x0c : IP Interrupt Status Register (Read/TOW)
//        bit 0 - ap_done (Read/TOW)
//        bit 1 - ap_ready (Read/TOW)
//        others - reserved
// 0x10 : Data signal of prediction
//        bit 31~0 - prediction[31:0] (Read)
// 0x14 : Control signal of prediction
//        bit 0  - prediction_ap_vld (Read/COR)
//        others - reserved
// 0x40 : Data signal of confidence
//        bit 31~0 - confidence[31:0] (Read)
// 0x44 : Control signal of confidence
//        bit 0  - confidence_ap_vld (Read/COR)
//        others - reserved
// 0x20 ~
// 0x3f : Memory 'probabilities' (6 * 32b)
//        Word n : bit [31:0] - probabilities[n]
// 0x80 ~
// 0xff : Memory 'features' (32 * 32b)
//        Word n : bit [31:0] - features[n]
// (SC = Self Clear, COR = Clear on Read, TOW = Toggle on Write, COH = Clear on Handshake)

#define XCAMERA_AI_CTRL_ADDR_AP_CTRL            0x00
#define XCAMERA_AI_CTRL_ADDR_GIE                0x04
#define XCAMERA_AI_CTRL_ADDR_IER                0x08
#define XCAMERA_AI_CTRL_ADDR_ISR                0x0c
#define XCAMERA_AI_CTRL_ADDR_PREDICTION_DATA    0x10
#define XCAMERA_AI_CTRL_BITS_PREDICTION_DATA    32
#define XCAMERA_AI_CTRL_ADDR_PREDICTION_CTRL    0x14
#define XCAMERA_AI_CTRL_ADDR_CONFIDENCE_DATA    0x40
#define XCAMERA_AI_CTRL_BITS_CONFIDENCE_DATA    32
#define XCAMERA_AI_CTRL_ADDR_CONFIDENCE_CTRL    0x44
#define XCAMERA_AI_CTRL_ADDR_PROBABILITIES_BASE 0x20
#define XCAMERA_AI_CTRL_ADDR_PROBABILITIES_HIGH 0x3f
#define XCAMERA_AI_CTRL_WIDTH_PROBABILITIES     32
#define XCAMERA_AI_CTRL_DEPTH_PROBABILITIES     6
#define XCAMERA_AI_CTRL_ADDR_FEATURES_BASE      0x80
#define XCAMERA_AI_CTRL_ADDR_FEATURES_HIGH      0xff
#define XCAMERA_AI_CTRL_WIDTH_FEATURES          32
#define XCAMERA_AI_CTRL_DEPTH_FEATURES          32

