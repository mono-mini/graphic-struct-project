#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QDir>
#include<QMessageBox>
#include <QVBoxLayout>
#include <QGroupBox>
#include <QTextStream>
#include <QFile>
#include <QFileDialog>
#include "mp.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_create_clicked()
{
    QString path = ui->path->toPlainText();
    if (path != "")
    {
        QDir().mkdir(path);
    }
    else
    {
        QMessageBox::about(this, "error", "error path");
        return;
    }
    QString name = ui->name->toPlainText();
    QString path2 = path + "/" + name;
    if (name != "")
    {
        QDir().mkdir(path2);
    }
    else
    {
        QMessageBox::about(this, "error", "error name");
        return;
    }
    bool isModul = ui->modul->isChecked();
    if (isModul == false)
    {
        progfn(path2, this);
    }
    else
    {
        modulfn(path2, name, this);
    }
    QMessageBox::about(this, "completed", "the project has\nbeen created");
    return;
}

void MainWindow::on_review_clicked()
{
    QString dir = QFileDialog::getExistingDirectory(this, "open directory", "~", QFileDialog::ShowDirsOnly);
    QFileInfo fileInfo(dir);
    ui->path->setText(fileInfo.path() + "/" + fileInfo.fileName());
}

