#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTextEdit>
#include <QDir>

class QKeyEvent;

class ConsoleEdit : public QTextEdit
{
    Q_OBJECT
public:
    explicit ConsoleEdit(QWidget *parent = nullptr);

    void setPromptPosition(int pos) { m_promptPos = pos; }
    int  promptPosition() const { return m_promptPos; }

    void setPromptString(const QString &p) { m_prompt = p; }
    QString promptString() const { return m_prompt; }

signals:
    void commandEntered(const QString &command);

protected:
    void keyPressEvent(QKeyEvent *e) override;

private:
    int m_promptPos = 0;        // posición mínima donde puede escribir/borrar
    QString m_prompt = ">> ";   // texto del prompt
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onCommandEntered(const QString &cmd);

private:
    ConsoleEdit *txtConsola;

    QString rutaActual;
    const QString prompt = ">> ";

    void inicializarUI();
    void inicializarEstiloConsola();

    void imprimirEncabezado();
    void insertarPrompt();

    void ejecutarComando(const QString &cmd);
    void comandoCD(const QString &rutaIngresada);
    void comandoMKDISK(const QString &rutaIngresada);

    void imprimir(const QString &texto);
};

#endif // MAINWINDOW_H
