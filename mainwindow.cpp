#include "mainwindow.h"

#include <QApplication>
#include <QMenuBar>
#include <QMenu>
#include <QAction>
#include <QFileDialog>
#include <QMessageBox>
#include <QFile>
#include <QTextStream>
#include <QCloseEvent>
#include <QStatusBar>
#include <QTextCursor>
#include <QFileInfo>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), textEdit(new QTextEdit(this))
{
    setCentralWidget(textEdit);

    // Меню "Файл"
    QMenu *fileMenu = menuBar()->addMenu("Файл");

    QAction *newAction = new QAction("Створити", this);
    QAction *openAction = new QAction("Відкрити", this);
    QAction *saveAction = new QAction("Зберегти", this);
    QAction *saveAsAction = new QAction("Зберегти як", this);
    QAction *exitAction = new QAction("Вихід", this);

    newAction->setShortcut(QKeySequence::New);
    openAction->setShortcut(QKeySequence::Open);
    saveAction->setShortcut(QKeySequence::Save);
    saveAsAction->setShortcut(QKeySequence::SaveAs);
    exitAction->setShortcut(QKeySequence::Quit);

    fileMenu->addAction(newAction);
    fileMenu->addAction(openAction);
    fileMenu->addAction(saveAction);
    fileMenu->addAction(saveAsAction);
    fileMenu->addSeparator();
    fileMenu->addAction(exitAction);

    // Меню "Тема"
    QMenu *themeMenu = menuBar()->addMenu("Тема");

    QAction *lightThemeAction = new QAction("Світла", this);
    QAction *darkThemeAction = new QAction("Темна", this);

    themeMenu->addAction(lightThemeAction);
    themeMenu->addAction(darkThemeAction);

    connect(newAction, &QAction::triggered, this, &MainWindow::newFile);
    connect(openAction, &QAction::triggered, this, &MainWindow::openFile);
    connect(saveAction, &QAction::triggered, this, &MainWindow::saveFile);
    connect(saveAsAction, &QAction::triggered, this, &MainWindow::saveFileAs);
    connect(exitAction, &QAction::triggered, this, &QWidget::close);

    connect(lightThemeAction, &QAction::triggered, this, &MainWindow::setLightTheme);
    connect(darkThemeAction, &QAction::triggered, this, &MainWindow::setDarkTheme);

    connect(textEdit->document(), &QTextDocument::contentsChanged,
            this, &MainWindow::documentWasModified);

    connect(textEdit, &QTextEdit::cursorPositionChanged,
            this, &MainWindow::updateStats);

    // Елементи статусного рядка
    statusPosition = new QLabel(this);
    statusChars = new QLabel(this);

    statusBar()->addPermanentWidget(statusPosition);
    statusBar()->addPermanentWidget(statusChars);

    resize(800, 600);
    currentFilePath = "";
    updateWindowTitle();
    updateStats();
    statusBar()->showMessage("Готово");
}

MainWindow::~MainWindow()
{
}

void MainWindow::newFile()
{
    if (!maybeSave())
        return;

    textEdit->clear();
    currentFilePath.clear();
    textEdit->document()->setModified(false);
    updateWindowTitle();
    updateStats();
    statusBar()->showMessage("Створено новий файл");
}

void MainWindow::openFile()
{
    if (!maybeSave())
        return;

    QString fileName = QFileDialog::getOpenFileName(
        this,
        "Відкрити файл",
        "",
        "Текстові файли (*.txt);;Усі файли (*.*)"
        );

    if (fileName.isEmpty())
        return;

    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Помилка", "Не вдалося відкрити файл.");
        return;
    }

    QTextStream in(&file);
    textEdit->setPlainText(in.readAll());
    file.close();

    currentFilePath = fileName;
    textEdit->document()->setModified(false);
    updateWindowTitle();
    updateStats();
    statusBar()->showMessage("Файл відкрито: " + QFileInfo(fileName).fileName());
}

void MainWindow::saveFile()
{
    if (currentFilePath.isEmpty()) {
        saveFileAs();
    } else {
        saveToFile(currentFilePath);
    }
}

void MainWindow::saveFileAs()
{
    QString fileName = QFileDialog::getSaveFileName(
        this,
        "Зберегти файл",
        "",
        "Текстові файли (*.txt);;Усі файли (*.*)"
        );

    if (fileName.isEmpty())
        return;

    saveToFile(fileName);
}

bool MainWindow::saveToFile(const QString &fileName)
{
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Помилка", "Не вдалося зберегти файл.");
        return false;
    }

    QTextStream out(&file);
    out << textEdit->toPlainText();
    file.close();

    currentFilePath = fileName;
    textEdit->document()->setModified(false);
    updateWindowTitle();
    updateStats();
    statusBar()->showMessage("Файл збережено: " + QFileInfo(fileName).fileName());

    return true;
}

bool MainWindow::maybeSave()
{
    if (!textEdit->document()->isModified())
        return true;

    QMessageBox::StandardButton ret;
    ret = QMessageBox::warning(
        this,
        "Текстовий редактор",
        "Документ було змінено.\nЗберегти зміни?",
        QMessageBox::Save | QMessageBox::Discard | QMessageBox::Cancel
        );

    if (ret == QMessageBox::Save)
        return currentFilePath.isEmpty()
                   ? (saveFileAs(), !textEdit->document()->isModified())
                   : saveToFile(currentFilePath);
    else if (ret == QMessageBox::Cancel)
        return false;

    return true;
}

void MainWindow::documentWasModified()
{
    updateWindowTitle();
    updateStats();
}

void MainWindow::updateStats()
{
    QString text = textEdit->toPlainText();
    int charsCount = text.length();

    QTextCursor cursor = textEdit->textCursor();
    int lineNumber = cursor.blockNumber() + 1;
    int columnNumber = cursor.positionInBlock() + 1;

    statusPosition->setText(QString("Рядок %1, Стовпець %2")
                                .arg(lineNumber)
                                .arg(columnNumber));

    statusChars->setText(QString("Символів: %1").arg(charsCount));
}

void MainWindow::updateWindowTitle()
{
    QString shownName;

    if (currentFilePath.isEmpty())
        shownName = "Без назви";
    else
        shownName = QFileInfo(currentFilePath).fileName();

    if (textEdit->document()->isModified())
        setWindowTitle(shownName + " * - Текстовий редактор");
    else
        setWindowTitle(shownName + " - Текстовий редактор");
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (maybeSave())
        event->accept();
    else
        event->ignore();
}

void MainWindow::setLightTheme()
{
    qApp->setStyleSheet("");
}

void MainWindow::setDarkTheme()
{
    qApp->setStyleSheet(
        "QMainWindow { background-color: #2b2b2b; color: white; }"
        "QTextEdit { background-color: #1e1e1e; color: #ffffff; }"
        "QMenuBar { background-color: #2b2b2b; color: white; }"
        "QMenuBar::item:selected { background-color: #3a3a3a; }"
        "QMenu { background-color: #2b2b2b; color: white; }"
        "QMenu::item:selected { background-color: #3a3a3a; }"
        "QStatusBar { background-color: #2b2b2b; color: white; }"
        "QLabel { color: white; }"
        );
}