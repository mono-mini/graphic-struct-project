#include "mp.h"
#include <QDir>
#include <QMessageBox>

void progfn(QString path, MainWindow *this2)
{
    QDir().mkdir(path + "/src");
    QDir().mkdir(path + "/includes");
    QDir().mkdir(path + "/build");

    QTextStream out(stdout);

    QFile main(path + "/src/main.cpp");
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


    QFile make(path + "/makefile");
    if (make.open(QIODevice::WriteOnly))
    {
        QTextStream out(&make);

        out << "all:\n"
            << "\tg++ -o build/main src/main.cpp";
    }
    else
    {
        QMessageBox::about(this2, "error", "error open make file");
        return;
    }
}

void modulfn(QString path, QString name, MainWindow *this2)
{
    QDir().mkdir(path + "/src");
    QDir().mkdir(path + "/includes");
    QDir().mkdir(path + "/build");

    QTextStream out(stdout);

    QFile main(path + "/src/" + name + ".cpp");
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

    QFile mainh(path + "/includes/" + name + ".h");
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


    QFile make(path + "/makefile");
    if (make.open(QIODevice::WriteOnly))
    {
        QTextStream out(&make);

        out << "all:\n"
            << "\tg++ -o build/main src/main.cpp";
    }
    else
    {
        QMessageBox::about(this2, "error", "error open make file");
        return;
    }
}
