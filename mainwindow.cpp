#include "mainwindow.h"

#include <QFont>
#include <QPalette>
#include <QTextCursor>
#include <QVBoxLayout>
#include <QKeyEvent>
#include <QFileInfo>
#include <QFileInfoList>
#include <QRegularExpression>

ConsoleEdit::ConsoleEdit(QWidget *parent)
    : QTextEdit(parent) {
    setAcceptRichText(false);
}

void ConsoleEdit::keyPressEvent(QKeyEvent *e) {
    if (e->key() == Qt::Key_Backspace)
    {
        QTextCursor c = textCursor();
        if (c.position() <= m_promptPos)
            return;
    }

    if (e->key() == Qt::Key_Left)
    {
        QTextCursor c = textCursor();
        if (c.position() <= m_promptPos)
            return;
    }

    if (e->key() == Qt::Key_Home)
    {
        QTextCursor c = textCursor();
        c.setPosition(m_promptPos);
        setTextCursor(c);
        return;
    }

    if (e->key() == Qt::Key_Return || e->key() == Qt::Key_Enter)
    {
        QTextCursor c = textCursor();

        QTextCursor lineCursor = c;
        lineCursor.movePosition(QTextCursor::StartOfLine, QTextCursor::KeepAnchor);
        QString linea = lineCursor.selectedText();

        QString comando = linea;
        if (linea.startsWith(m_prompt))
            comando = linea.mid(m_prompt.size());

        comando = comando.trimmed();

        QTextEdit::keyPressEvent(e);

        emit commandEntered(comando);
        return;
    }

    QTextEdit::keyPressEvent(e);
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , txtConsola(nullptr) {
    inicializarUI();
    inicializarEstiloConsola();

    rutaActual = QDir::homePath();

    imprimirEncabezado();

    connect(txtConsola, &ConsoleEdit::commandEntered,
            this, &MainWindow::onCommandEntered);

    resize(1200,700);
}

MainWindow::~MainWindow() {
}

void MainWindow::inicializarUI() {
    QWidget *central = new QWidget(this);
    setCentralWidget(central);

    QVBoxLayout *layout = new QVBoxLayout(central);

    txtConsola = new ConsoleEdit(this);
    layout->addWidget(txtConsola);
}

void MainWindow::inicializarEstiloConsola() {
    QFont f("Consolas");
    f.setPointSize(12);
    txtConsola->setFont(f);

    QPalette pal = txtConsola->palette();
    pal.setColor(QPalette::Base, Qt::black);
    pal.setColor(QPalette::Text, Qt::white);
    txtConsola->setPalette(pal);

    txtConsola->setPromptString(prompt);
}

void MainWindow::imprimirEncabezado() {
    const int width = 54;
    QString linea(width, '=');
    QString titulo = "- - SISTEMA DE ARCHIVOS - - Cristopher Rivera 22441169";

    int leftSpaces = (width - titulo.size()) / 2;
    if (leftSpaces < 0) leftSpaces = 0;
    QString lineaTitulo = QString(leftSpaces, ' ') + titulo;

    txtConsola->clear();

    imprimir(linea);
    imprimir(lineaTitulo);
    imprimir(linea);
    imprimir("");
    imprimir(rutaActual);

    insertarPrompt();
}

void MainWindow::insertarPrompt() {
    QTextCursor c = txtConsola->textCursor();
    c.movePosition(QTextCursor::End);
    txtConsola->setTextCursor(c);

    txtConsola->insertPlainText("\n");
    txtConsola->insertPlainText(prompt);

    QTextCursor afterPrompt = txtConsola->textCursor();
    txtConsola->setPromptPosition(afterPrompt.position());
}

void MainWindow::imprimir(const QString &texto) {
    txtConsola->append(texto);
}

void MainWindow::onCommandEntered(const QString &cmd) {
    QString comando = cmd;

    if (comando.isEmpty())
    {
        insertarPrompt();
        return;
    }

    ejecutarComando(comando);

    insertarPrompt();
}

void MainWindow::ejecutarComando(const QString &cmd) {
    QString linea = cmd.trimmed();
    if (linea.isEmpty())
        return;

    QStringList partes = linea.split(QRegularExpression("\\s+"), Qt::SkipEmptyParts);
    QString nombreCmd = partes[0].toLower();

    int idxDespuesNombre = linea.indexOf(QRegularExpression("\\s+"));
    QString params = (idxDespuesNombre == -1)
                         ? QString()
                         : linea.mid(idxDespuesNombre).trimmed();

    if (nombreCmd == "cd") {
        QRegularExpression rePath(
            "-path\\s*=\\s*(\"([^\"]+)\"|(\\S+))",
            QRegularExpression::CaseInsensitiveOption
            );

        QRegularExpressionMatch mPath = rePath.match(params);

        if (!mPath.hasMatch()) {
            imprimir("Comando correcto: cd -path= <ruta>");
            return;
        }

        QString ruta;

        if (!mPath.captured(2).isEmpty())
            ruta = mPath.captured(2);
        else
            ruta = mPath.captured(3);

        ruta = ruta.trimmed();

        if (ruta.isEmpty()) {
            imprimir("La ruta no puede estar vacía.");
            return;
        }

        comandoCD(ruta);
        return;
    }

    // Ejemplo: comando "cls" para limpiar la pantalla
    if (nombreCmd == "cls")
    {
        txtConsola->clear();
        imprimirEncabezado();
        return;
    }

    // Ejemplo: comando "pwd" para mostrar ruta actual
    if (nombreCmd == "pwd")
    {
        imprimir("Ruta actual: " + rutaActual);
        return;
    }

    if (nombreCmd == "mkdisk") {
        QRegularExpression rePath(
            "-path\\s*=\\s*(\"([^\"]+)\"|(\\S+))",
            QRegularExpression::CaseInsensitiveOption
            );

        QRegularExpressionMatch mPath = rePath.match(params);

        if (!mPath.hasMatch()) {
            imprimir("Comando correcto: mkdisk -path= <ruta>");
            return;
        }

        QString ruta;

        if (!mPath.captured(2).isEmpty())
            ruta = mPath.captured(2);
        else
            ruta = mPath.captured(3);

        ruta = ruta.trimmed();

        if (ruta.isEmpty()) {
            imprimir("La ruta no puede estar vacía.");
            return;
        }

        comandoCD(ruta);
        return;
    }

    // Aquí puedes seguir agregando:
    // if (nombreCmd == "mkdisk") { ... }
    // if (nombreCmd == "rmdisk") { ... }
    // etc.

    imprimir("Comando no reconocido.");
}


void MainWindow::comandoCD(const QString &rutaIngresada) {
    QString ruta = rutaIngresada.trimmed();

    QDir dir(rutaActual);

    if (ruta == "..")
    {
        if (!dir.cdUp())
        {
            imprimir("No se pudo subir al directorio.");
            return;
        }
        rutaActual = dir.absolutePath();
        imprimir(rutaActual);
        return;
    }

    bool esAbsoluta = QFileInfo(ruta).isAbsolute() || ruta.contains(":");

    if (esAbsoluta)
    {
        QDir absoluta(ruta);
        if (!absoluta.exists())
        {
            imprimir("La ruta no existe.");
            return;
        }

        rutaActual = absoluta.absolutePath();
        imprimir(rutaActual);
        return;
    }

    if (!dir.cd(ruta))
    {
        imprimir("La ruta no existe.");
        return;
    }

    rutaActual = dir.absolutePath();
    imprimir(rutaActual);
}

void MainWindow::comandoMKDISK(const QString &rutaIngresada) {
    QString ruta = rutaIngresada.trimmed();

    QDir dir(rutaActual);
}
