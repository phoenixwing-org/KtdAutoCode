/**
 * @copyright   Kevin
 * @license     MIT
 * @author      Kevin
 * @file        test_KtAutoCodeCmd.h
 * @version		V1.0
 * @brief		Command class
 */

#ifndef test_KtAutoCodeCmd_H
#define test_KtAutoCodeCmd_H

// Qt
#include <QObject>
// class pre-declare
class test_KtAutoCodeCore;
class test_KtAutoCodeParam;
class test_KtAutoCodeDlg;

/**
 * @brief Class test_KtAutoCodeCmd
 */
class test_KtAutoCodeCmd : public QObject {
    Q_OBJECT;
    Q_DISABLE_COPY(test_KtAutoCodeCmd);

public:
    explicit test_KtAutoCodeCmd(QObject* parent = nullptr);
    ~test_KtAutoCodeCmd() override;

public:
    /**
     * @brief Print Message
     * @param[in] iMsg message
     */
    void debug(const QString& iMsg);

    /**
     * @brief Build Dialog
     */
    int buildDialog();

    /**
     * @brief Give My Panel
     */
    test_KtAutoCodeDlg* giveMyPanel() const;

public slots:

    /**
     * @brief on Apply
     */
    int onApply();

    /**
     * @brief on Clear
     */
    int onClear();

    /**
     * @brief on RemoveFiles
     */
    int onRemoveFiles();

private:
    test_KtAutoCodeCore*  core;
    test_KtAutoCodeParam* parameter;
    test_KtAutoCodeDlg*   dialog;
};

#endif // test_KtAutoCodeCmd_H
