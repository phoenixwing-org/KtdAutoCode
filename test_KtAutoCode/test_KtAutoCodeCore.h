/**
 * @copyright   Kevin
 * @license     MIT
 * @author      Kevin
 * @file        test_KtAutoCodeCore.h
 * @version		V1.0
 * @brief		Core class
 */

#ifndef test_KtAutoCodeCore_H
#define test_KtAutoCodeCore_H

// Qt
#include <QObject>

// kevin
#include "test_KtAutoCodeParam.h"

/**
 * @brief Class test_KtAutoCodeCore
 */
class test_KtAutoCodeCore {
    Q_DISABLE_COPY(test_KtAutoCodeCore);

public:
    explicit test_KtAutoCodeCore();
    ~test_KtAutoCodeCore();

public:
    /**
     * @brief calculate
     * @return int, 0: succeed, plus: failed
     */
    int calculate();

    /**
     * @brief get Message
     */
    QString getMessage() const {
        return ErrMsg;
    };

    /**
     * @brief pretreat
     * @return int, 0: succeed, plus: failed
     */
    int pretreat();

    /**
     * @brief remove Files
     * @return count
     */
    int removeFiles();

public:
    /// @brief parameter
    test_KtAutoCodeParam* parameter;

private:
    int     pretreatState{1};
    QString ErrMsg{};
};

#endif // test_KtAutoCodeCore_H
