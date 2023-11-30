/**
 * @copyright   Shanghai Kuntai Software Technology Co., Ltd. 2021
 * @license     Shanghai Kuntai Private license.
 * @author      Kuntai
 * @file        KtdAutoCodeItf.h
 * @version		V1.0
 * @brief       Shared export macro define
 * @details     KtdAutoCodeItf_EXPORTS is defined in MSVC or CMakeLists.txt file.
 * ExportedByKtdAutoCodeItf is used for windows lib
 */
#ifndef _KtdAutoCodeItf_EXPORT_H_
#define _KtdAutoCodeItf_EXPORT_H_
#ifdef _WIN32
#if defined(KtdAutoCodeItf_EXPORTS)
#define ExportedByKtdAutoCodeItf __declspec(dllexport)
#else
#define ExportedByKtdAutoCodeItf __declspec(dllimport)
#endif
#else
#define ExportedByKtdAutoCodeItf
#endif

#endif
