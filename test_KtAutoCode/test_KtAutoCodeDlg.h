#ifndef test_KtAutoCodeDlg_H
#define test_KtAutoCodeDlg_H

#include <QMainWindow>
#include <QTranslator>

#include "test_KtAutoCodeParam.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class test_KtAutoCodeDlg;
}
QT_END_NAMESPACE

class test_KtAutoCodeDlg : public QWidget {
    Q_OBJECT

public:
    test_KtAutoCodeDlg(QWidget* parent = nullptr);
    ~test_KtAutoCodeDlg();

signals:
    void valueChanged();
    void apply();
    void clear();
    void removeFiles();

public:
    /**
     * @brief Set Accept On Notify Of Value Change
     * @param[in] ipDialogAgent Value Change Agent
     */
    // void SetAcceptOnNotifyOfValueChange(CATDialogAgent* ipDialogAgent);

    /** @brief Set Params to Dialog */
    int UpdateDialog();

    /** @brief Update Params From Dialog */
    int UpdateInfos();

    /** @brief Update dialog Sensitivity */
    void UpdateSensitivity();

    /** @brief show Message */
    void showMessage(const QString& msg);

    /** @brief clear Message */
    void clearMessage();

public:
    test_KtAutoCodeParam* parameter;

private:
    Ui::test_KtAutoCodeDlg* ui;
};
#endif // test_KtAutoCodeDlg_H
