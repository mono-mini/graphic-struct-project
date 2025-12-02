#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "mp.h"
#include <QFileDialog>
#include <QStyleFactory>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    QPixmap pix(":/img/img/1666644309_16-7fon-club-p-volk-vid-sboku-23-3946260352.png");
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_create_clicked()
{
    if (ui->module->isChecked())
    {
        modulfn(ui->path->text(), ui->name->text(), this);
    }
    else
    {
        int i = ui->build_system->currentIndex();
        progfn(ui->path->text(), this, i, ui->name->text());
    }
}


void MainWindow::on_review_clicked()
{
    QString folderPath = QFileDialog::getExistingDirectory(
        this,
        "Выберите папку",
        ".",
        QFileDialog::ShowDirsOnly | QFileDialog::DontResolveSymlinks
        );
    ui->path->setText(folderPath);
}

