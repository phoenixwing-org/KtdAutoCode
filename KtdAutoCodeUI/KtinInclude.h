/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @SPDX-License-Identifier: Apache-2.0
 * @author      Kuntai
 * @file        KtinInclude.h
 */

// Qt
#include <QDebug>
#include <QMessageBox>

// Kt
#include "../KtdAutoCodeItf/public/KtdAutoCodeParam.h"
#include "../KtdAutoCodeItf/public/KtdAutoCodeTableModel.h"
#include "KtCoreDefine.h"
#include "KtTimer.h"
#include "KtdAutoCodeDefine.h"

// 3rd
#include "spdlog/spdlog.h"

// micro define
#define KT_FILE_PLUGIN_KtdAutoCode "KtdAutoCode.plugin.json"
#define KT_FILE_TOOLBAR_KtdAutoCode "KtdAutoCode.toolbar.json"
#define KT_IID_TOOLBAR_KtdAutoCode_Main "cn.kt.module.KtdAutoCode.Main"
#define KT_IID_TOOLBAR_KtdAutoCode_Left "cn.kt.module.KtdAutoCode.Left"
#define KT_IID_TOOLBAR_KtdAutoCode_Table "cn.kt.module.KtdAutoCode.Table"
#define KT_IID_TOOLBAR_KtdAutoCode_Output "cn.kt.module.KtdAutoCode.Output"
#define KT_IID_TOOLBAR_KtdAutoCode_Project "cn.kt.module.KtdAutoCode.Project"
#define KT_IID_TOOLBAR_KtdAutoCode_Property "cn.kt.module.KtdAutoCode.Property"
#define KT_IID_TOOLBAR_KtdAutoCode_Replace "cn.kt.module.KtdAutoCode.Replace"

// 图像的尺寸

#define TOOL_EXPAND_WIDTH 230
#define TOOL_EXPAND_HEIGHT 150

#define IAMGE_PROPERTY_WIDTH TOOL_EXPAND_WIDTH
#define IAMGE_PROPERTY_HEIGHT 135

#define TOOL_ACTIVE_WIDTH 48

// 定义KT_INSIDE_LOG
#define KT_INSIDE_LOG() spdlog::info(__FUNCTION__)
