/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2022
 * @license     LGPL 3.0
 * @author      Kuntai
 * @file        KtinInclude.h
 */

// Qt
#include <QDebug>
#include <QMessageBox>

// Kt
#include "KtCoreDefine.h"
#include "KtdAutoCodeDefine.h"

// micro define
#define KT_APPNAME_KtAutoCode "KtdAutoCode"
#define KT_FILE_KtAutoCode_CONFIG "KtdAutoCode.config.json"

// micro define
#define KT_FILE_PLUGIN_KtdAutoCode "KtdAutoCode.plugin.json"
#define KT_FILE_TOOLBAR_KtdAutoCode "KtdAutoCode.toolbar.json"
#define KT_IID_TOOLBAR_KtdAutoCode_main "cn.kt.module.KtdAutoCode.main"
#define KT_IID_TOOLBAR_KtdAutoCode_Left "cn.kt.module.KtdAutoCode.left"
#define KT_IID_TOOLBAR_KtdAutoCode_ToolExpand1 "cn.kt.module.KtdAutoCode.toolExpand1"
#define KT_IID_TOOLBAR_KtdAutoCode_ToolExpand2 "cn.kt.module.KtdAutoCode.toolExpand2"
#define KT_IID_TOOLBAR_KtdAutoCode_Control1 "cn.kt.module.KtdAutoCode.Control1"
#define KT_IID_TOOLBAR_KtdAutoCode_Control2 "cn.kt.module.KtdAutoCode.Control2"

// 图像的尺寸

#define TOOL_EXPAND_WIDTH 230
#define TOOL_EXPAND_HEIGHT 120

#define IAMGE_PROPERTY_WIDTH TOOL_EXPAND_WIDTH
#define IAMGE_PROPERTY_HEIGHT 90

#define TOOL_ACTIVE_WIDTH 48

#define PROPERTY_WIDTH TOOL_EXPAND_WIDTH
#define PROPERTY_HEIGHT 400

#define PROPERTY_LABEL_WIDTH 100
#define PROPERTY_LABEL_HEIGHT 40

#define LAW_POINT_WIDTH IMAGE_PARSE_AREA_WIDTH
#define IMAGE_PARSE_AREA_WIDTH 600
#define LAW_POINT_HEIGHT 200

#define GRID_HORIZONTAL_LINE_COUNT 8
#define GRID_VERTICAL_LINE_COUNT 12

#define MARGIN_TOP 5
#define MARGIN_LEFT 0
#define MARGIN_RIGHT 0
#define MARGIN_BOTTOM 5

// control horizontal distance between _seriesVer and image
#define IMAGE_MARGIN_LEFT 20

#define END_PADDING 10
#define START_PADDING 10
