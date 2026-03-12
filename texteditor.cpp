#include "texteditor.h"
#include "ui_texteditor.h"

TextEditor::TextEditor(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::TextEditor)
{
    ui->setupUi(this);
}

TextEditor::~TextEditor()
{
    delete ui;
}

void TextEditor::on_pushButton_clicked()
{
    curFile->txt->text = ui->textEdit->toPlainText();

    curFile->fileSize = curFile->txt->text.toUtf8().size();
    curFile->lastModifiedDate = QDateTime::currentDateTime();

    QMessageBox::information(this, "All Good", "File saved succesfully.");
}

void TextEditor::setFile(Node* file) {
        if(file == nullptr){
            QMessageBox::warning(this, "Error", "Couldn't open file.");
            return;
        }
        curFile = file;
        ui->textEdit->setText(file->txt->text);
        this->setWindowTitle("Editing: " + file->getName());
}


void TextEditor::on_pushButton_2_clicked()
{
    this->close();
}

