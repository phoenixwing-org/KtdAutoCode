/**
 * @copyright   Kevin
 * @license     MIT
 * @author      Kevin
 * @file        test_KtAutoCodeParam.h
 * @version		V1.0
 * @brief		parameter class
 */

#ifndef test_KtAutoCodeParam_H
#define test_KtAutoCodeParam_H

#include <QString>

#define KevinSetNULL(pointer) pointer = NULL
#define KevinDelete(pointer) \
    delete pointer;          \
    pointer = NULL

class KevinClass;

/**
 * @brief Class test_KtAutoCodeParam
 */
class test_KtAutoCodeParam {

public:
    /** @brief Standard constructors and destructors */
    test_KtAutoCodeParam(QObject* parent = nullptr);
    virtual ~test_KtAutoCodeParam();

    /** @brief Copy constructor and equal operator */
    test_KtAutoCodeParam(const test_KtAutoCodeParam&);
    test_KtAutoCodeParam& operator=(const test_KtAutoCodeParam&);

public:
    // START KEVIN CAA WIZARD SECTION test_KtAutoCode PARAM DECLARATION

    // clang-format off

    // @app Kt Auto Code
    // @version 3.4.0, (2024)

    /**
     * @brief Kevin String
     * @author Kevin
     * @date 2022-11-18
     * @note Note 1
     * @id 1
     */
    QString KevinString;

    /**
     * @brief Kevin Counter
     * @author Kevin
     * @date 2022-11-18
     * @note Note 3
     * @id 2
     */
    int KevinCounter;

    /**
     * @brief Time Total
     * @author Kevin
     * @date 2022-11-18
     * @note Note 4
     * @id 3
     */
    double KevinLength;

    /**
     * @brief Error Code
     * @author Kevin
     * @date 2022-11-18
     * @note Note 100
     * @id 100
     */
    int ErrorCode;

    // clang-format on
    // END KEVIN CAA WIZARD SECTION test_KtAutoCode PARAM DECLARATION
};
#endif
