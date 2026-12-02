#include "MainWindow.h"

#include "RegexAnalyzer.h"

#include <QCoreApplication>
#include <QHeaderView>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QSplitter>
#include <QStatusBar>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle("Regex Engine");
    resize(900, 640);

    buildUi();

    const QString dbPath = QCoreApplication::applicationDirPath() + "/regex_history.db";
    if (!database_.open(dbPath))
    {
        QMessageBox::warning(this, "Database",
                             "Could not open SQLite database:\n" + database_.lastError());
    }

    refreshHistory();
    statusBar()->showMessage("Database: " + dbPath);
}

void MainWindow::buildUi()
{
    auto* central = new QWidget(this);
    auto* rootLayout = new QVBoxLayout(central);

    auto* regexLayout = new QHBoxLayout();
    regexLayout->addWidget(new QLabel("Regex:", this));
    regexEdit_ = new QLineEdit(this);
    regexEdit_->setPlaceholderText("Example: a(b|c)*");
    regexLayout->addWidget(regexEdit_);
    rootLayout->addLayout(regexLayout);

    auto* textLayout = new QHBoxLayout();
    textLayout->addWidget(new QLabel("Text:", this));
    textEdit_ = new QLineEdit(this);
    textEdit_->setPlaceholderText("Example: abbc");
    textLayout->addWidget(textEdit_);
    rootLayout->addLayout(textLayout);

    auto* buttonLayout = new QHBoxLayout();
    auto* analyzeButton = new QPushButton("Analyze", this);
    auto* matchButton = new QPushButton("Match", this);
    auto* loadButton = new QPushButton("Load selected", this);
    auto* deleteButton = new QPushButton("Delete selected", this);
    auto* clearButton = new QPushButton("Clear history", this);
    buttonLayout->addWidget(analyzeButton);
    buttonLayout->addWidget(matchButton);
    buttonLayout->addWidget(loadButton);
    buttonLayout->addWidget(deleteButton);
    buttonLayout->addWidget(clearButton);
    rootLayout->addLayout(buttonLayout);

    auto* splitter = new QSplitter(Qt::Vertical, this);

    resultView_ = new QPlainTextEdit(this);
    resultView_->setReadOnly(true);
    resultView_->setPlaceholderText("Results will appear here.");
    splitter->addWidget(resultView_);

    historyTable_ = new QTableWidget(this);
    historyTable_->setColumnCount(6);
    historyTable_->setHorizontalHeaderLabels(
        QStringList() << "ID" << "Time" << "Regex" << "Text" << "Valid" << "Matched");
    historyTable_->setSelectionBehavior(QAbstractItemView::SelectRows);
    historyTable_->setSelectionMode(QAbstractItemView::SingleSelection);
    historyTable_->setEditTriggers(QAbstractItemView::NoEditTriggers);
    historyTable_->horizontalHeader()->setStretchLastSection(true);
    historyTable_->verticalHeader()->setVisible(false);
    splitter->addWidget(historyTable_);
    splitter->setStretchFactor(0, 3);
    splitter->setStretchFactor(1, 2);

    rootLayout->addWidget(splitter);
    setCentralWidget(central);

    connect(analyzeButton, &QPushButton::clicked, this, &MainWindow::onAnalyze);
    connect(matchButton, &QPushButton::clicked, this, &MainWindow::onMatch);
    connect(loadButton, &QPushButton::clicked, this, &MainWindow::onLoadSelected);
    connect(deleteButton, &QPushButton::clicked, this, &MainWindow::onDeleteSelected);
    connect(clearButton, &QPushButton::clicked, this, &MainWindow::onClearHistory);
    connect(historyTable_, &QTableWidget::cellDoubleClicked, this, &MainWindow::onLoadSelected);
}

void MainWindow::showResult(const RegexEngine::Result& result, const QString& extraLine)
{
    QString text;
    if (!extraLine.isEmpty())
    {
        text += extraLine + "\n\n";
    }

    if (!result.valid)
    {
        text += "Status: INVALID\n";
        text += "Error: " + QString::fromStdString(result.errorMessage) + "\n";
        resultView_->setPlainText(text);
        return;
    }

    text += "Status: VALID\n\n";
    text += "Tokens:\n";
    for (const Token& token : result.tokens)
    {
        text += "  " + QString::fromStdString(tokenToString(token)) + "\n";
    }

    if (result.ast != nullptr)
    {
        RegexAnalyzer analyzer;
        text += "\n";
        text += QString::fromStdString(analyzer.format(result.analysis, *result.ast));
    }

    resultView_->setPlainText(text);
}

void MainWindow::saveHistory(const RegexEngine::Result& result, const QString& pattern, const QString& text, bool matchWasTried)
{
    HistoryRecord record;
    record.regex = pattern;
    record.testText = text;
    record.valid = result.valid;
    record.error = QString::fromStdString(result.errorMessage);
    record.matched = -1;
    if (matchWasTried && result.valid)
    {
        record.matched = result.matched ? 1 : 0;
    }

    if (!database_.add(record))
    {
        statusBar()->showMessage("Could not save history: " + database_.lastError());
        return;
    }

    refreshHistory();
}

void MainWindow::onAnalyze()
{
    const std::string pattern = regexEdit_->text().toStdString();
    const RegexEngine::Result result = engine_.analyze(pattern);
    showResult(result, QString());
    saveHistory(result, regexEdit_->text(), textEdit_->text(), false);
}

void MainWindow::onMatch()
{
    const std::string pattern = regexEdit_->text().toStdString();
    const std::string input = textEdit_->text().toStdString();
    const RegexEngine::Result result = engine_.analyzeAndMatch(pattern, input);

    QString extra;
    if (result.valid)
    {
        extra = result.matched ? "Match: YES" : "Match: NO";
    }

    showResult(result, extra);
    saveHistory(result, regexEdit_->text(), textEdit_->text(), true);
}

void MainWindow::refreshHistory()
{
    const QVector<HistoryRecord> records = database_.loadAll();
    historyTable_->setRowCount(records.size());

    for (int row = 0; row < records.size(); ++row)
    {
        const HistoryRecord& record = records[row];
        QString matchedText = "-";
        if (record.matched == 1)
        {
            matchedText = "YES";
        }
        else if (record.matched == 0)
        {
            matchedText = "NO";
        }

        historyTable_->setItem(row, 0, new QTableWidgetItem(QString::number(record.id)));
        historyTable_->setItem(row, 1, new QTableWidgetItem(record.createdAt));
        historyTable_->setItem(row, 2, new QTableWidgetItem(record.regex));
        historyTable_->setItem(row, 3, new QTableWidgetItem(record.testText));
        historyTable_->setItem(row, 4, new QTableWidgetItem(record.valid ? "YES" : "NO"));
        historyTable_->setItem(row, 5, new QTableWidgetItem(matchedText));
    }

    historyTable_->resizeColumnsToContents();
}

int MainWindow::selectedHistoryId() const
{
    const int row = historyTable_->currentRow();
    if (row < 0)
    {
        return -1;
    }
    QTableWidgetItem* idItem = historyTable_->item(row, 0);
    if (idItem == nullptr)
    {
        return -1;
    }
    return idItem->text().toInt();
}

void MainWindow::onLoadSelected()
{
    const int row = historyTable_->currentRow();
    if (row < 0)
    {
        return;
    }

    QTableWidgetItem* regexItem = historyTable_->item(row, 2);
    QTableWidgetItem* textItem = historyTable_->item(row, 3);
    if (regexItem != nullptr)
    {
        regexEdit_->setText(regexItem->text());
    }
    if (textItem != nullptr)
    {
        textEdit_->setText(textItem->text());
    }
}

void MainWindow::onDeleteSelected()
{
    const int id = selectedHistoryId();
    if (id < 0)
    {
        return;
    }

    database_.remove(id);
    refreshHistory();
}

void MainWindow::onClearHistory()
{
    database_.clear();
    refreshHistory();
}
