#ifndef TEXTEDITOR_H
#define TEXTEDITOR_H

#include <QDialog>
#include <QFile>
#include "Node.h"
#include <qmessagebox.h>

namespace Ui {
class TextEditor;
}

class TextEditor : public QDialog
{
    Q_OBJECT

public:
    Node* curFile;

    explicit TextEditor(QWidget *parent = nullptr);
    ~TextEditor();

    void setFile(Node* file);

private slots:
    void on_pushButton_clicked();

    void on_pushButton_2_clicked();

private:
    Ui::TextEditor *ui;
    QString curFilePath;
};

#endif // TEXTEDITOR_H
