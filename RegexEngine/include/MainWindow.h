#pragma once

#include "HistoryDatabase.h"
#include "RegexEngine.h"

#include <QMainWindow>
#include <QLineEdit>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QTableWidget>

class MainWindow : public QMainWindow
{
    Q_OBJECT

    public:
        explicit MainWindow(QWidget* parent = nullptr);

    private slots:
        void onAnalyze();
        void onMatch();
        void onLoadSelected();
        void onDeleteSelected();
        void onClearHistory();

    private:
        void buildUi();
        void refreshHistory();
        void showResult(const RegexEngine::Result& result, const QString& extraLine);
        void saveHistory(const RegexEngine::Result& result, const QString& pattern, const QString& text, bool matchWasTried);
        int selectedHistoryId() const;

        QLineEdit* regexEdit_ = nullptr;
        QLineEdit* textEdit_ = nullptr;
        QPlainTextEdit* resultView_ = nullptr;
        QTableWidget* historyTable_ = nullptr;

        RegexEngine engine_;
        HistoryDatabase database_;
};
