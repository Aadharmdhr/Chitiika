#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QWidget>
#include <QStackedWidget>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>

// -----------------------------------------------------
// Chitikka - Hair Recommendation UI (frontend only)
// Qt Widgets version
//
// This class only handles the two screens (upload page
// and results page) and switching between them.
// There is no face detection / classification /
// recommendation logic here yet - see the TODO comments
// in mainwindow.cpp inside onSubmitClicked().
// -----------------------------------------------------

class MainWindow : public QWidget
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void onUploadBoxClicked();   // opens file dialog to pick a photo
    void onSubmitClicked();      // switches to results page
    void onBackClicked();        // switches back to upload page

private:
    QWidget* buildUploadPage();
    QWidget* buildResultsPage();

    QStackedWidget *stack;

    // ---- upload page widgets ----
    QLabel      *uploadBoxLabel;   // shows "Upload Your Photo" or the chosen image
    QLineEdit   *hairTypeInput;
    QPushButton *submitButton;

    QString      chosenPhotoPath; // path of the photo the user picked

    // ---- results page widgets ----
    QLabel      *faceShapeLabel;
    QLabel      *tipsLabel;
    QPushButton *backButton;
};

#endif // MAINWINDOW_H
