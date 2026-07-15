/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @SPDX-License-Identifier: Apache-2.0
 * @author      Kuntai
 * @file        KtinInclude.h
 */

// Qt
#include <QDebug>

// Kt
#include "KtCoreDefine.h"
#include "KtdAutoCodeDefine.h"

// 3rd
#include "spdlog/spdlog.h"

// 定义KT_INSIDE_LOG
#define KT_INSIDE_LOG() spdlog::info(__FUNCTION__)

// micro define
#define KT_APPNAME_KtAutoCode "KtAutoCode"
#define KT_FILE_KtAutoCode_CONFIG "KtAutoCodeUserData.json"
