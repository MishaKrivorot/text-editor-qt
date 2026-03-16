#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTextEdit>
#include <QLabel>

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

protected:
    void closeEvent(QCloseEvent *event) override;

private slots:
    void newFile();
    void openFile();
    void saveFile();
    void saveFileAs();
    void documentWasModified();
    void updateStats();
    void setLightTheme();
    void setDarkTheme();

private:
    QTextEdit *textEdit;
    QLabel *statusPosition;
    QLabel *statusChars;
    QString currentFilePath;

    bool maybeSave();
    bool saveToFile(const QString &fileName);
    void updateWindowTitle();
};

#endif // MAINWINDOW_H