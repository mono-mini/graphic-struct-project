#include "mp.h"
#include <QDir>
#include <QMessageBox>
#include <QTextStream>
#include <QCoreApplication>

void progfn(QString path, MainWindow *this2, int ci, QString name)
{
    if (name == "")
    {
        QMessageBox::about(this2, "error", "error name is empty");
        return;
    }
    if (path == "")
    {
        QMessageBox::about(this2, "error", "error path is empty");
        return;
    }

    QString full_path = path + "/" + name;
    QDir().mkdir(full_path);
    QDir().mkdir(full_path + "/src");
    QDir().mkdir(full_path + "/includes");
    QDir().mkdir(full_path + "/build");

    QTextStream out(stdout);

    QFile main(full_path + "/src/main.cpp");
    if (main.open(QIODevice::WriteOnly))
    {
        QTextStream out(&main);

        out << "#include <iostream>\n\n"
            << "int main(int argc, char **argv)\n{\n"
            << "\treturn 0;\n}";
    }
    else
    {
        QMessageBox::about(this2, "error", "error open main.cpp file");
        return;
    }
    if (ci == 1)
    {
        QString cmake_code_text;
        QFile code_make(":/mcm/make_code");
        if (code_make.open(QIODevice::ReadOnly))
        {
            QTextStream in(&code_make);
            cmake_code_text = in.readAll();
        }
        else
        {
            QMessageBox::about(this2, "error", "error open data");
            return;
        }

        QFile make(full_path + "/MakeFile");
        if (make.open(QIODevice::WriteOnly))
        {
            QTextStream out(&make);

            out << cmake_code_text;
        }
        else
        {
            QMessageBox::about(this2, "error", "error open MakeFile file");
            return;
        }
    }
    else if (ci == 0)
    {
        QString myPath = QCoreApplication::applicationDirPath();
        QString make_code_text;
        QFile code_make(":/mcm/cmake_code");
        if (code_make.open(QIODevice::ReadOnly))
        {
            QTextStream in(&code_make);
            make_code_text = in.readAll();
        }
        else
        {
            QMessageBox::about(this2, "error", "error open data");
            return;
        }

        QFile make(full_path + "/CMakeLists.txt");
        if (make.open(QIODevice::WriteOnly))
        {
            QTextStream out(&make);

            out << make_code_text;
        }
        else
        {
            QMessageBox::about(this2, "error", "error open cmake file");
            return;
        }
    }
}

void modulfn(QString path, QString name, MainWindow *this2)
{
    QString full_path = path + "/" + name;
    QDir().mkdir(full_path);
    QDir().mkdir(full_path + "/src");
    QDir().mkdir(full_path + "/includes");
    QDir().mkdir(full_path + "/build");

    QTextStream out(stdout);

    QFile main(full_path + "/src/" + name + ".cpp");
    if (main.open(QIODevice::WriteOnly))
    {
        QTextStream out(&main);

        out << "#include <iostream>\n\n"
            << "void " + name + "()\n{\n"
            << "\t\n}";
    }
    else
    {
        QMessageBox::about(this2, "error", "error open main.cpp file");
        return;
    }

    QFile mainh(full_path + "/includes/" + name + ".h");
    if (mainh.open(QIODevice::WriteOnly))
    {
        QTextStream out(&mainh);

        out << "#ifndef " + name.toUpper() + "_H\n"
            << "#define " + name.toUpper() + "_H\n\n"
            << "void " + name + "();\n\n"
            << "#endif // " + name.toUpper() + "_H\n";
    }
    else
    {
        QMessageBox::about(this2, "error", "error open main.cpp file");
        return;
    }
}
