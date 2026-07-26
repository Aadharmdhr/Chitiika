#include "mainwindow.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>
#include <QFileDialog>
#include <QPixmap>

// small helper so we don't repeat the same styling code everywhere
// (this just makes a plain colored box with rounded corners, used
// for the placeholder boxes in the wireframe)
static QLabel* makeBox(const QString &text, const QString &bgColor,
                       const QString &textColor, int minHeight)
{
    QLabel *box = new QLabel(text);
    box->setAlignment(Qt::AlignCenter);
    box->setMinimumHeight(minHeight);
    box->setWordWrap(true);
    box->setStyleSheet(
        QString("background-color: %1; color: %2; border-radius: 6px; font-size: 14px;")
            .arg(bgColor, textColor)
    );
    return box;
}

MainWindow::MainWindow(QWidget *parent)
    : QWidget(parent)
{
    // whole window background (light color behind the teal "card")
    setStyleSheet("MainWindow { background-color: #eafafa; }");

    stack = new QStackedWidget(this);
    stack->addWidget(buildUploadPage());
    stack->addWidget(buildResultsPage());
    stack->setCurrentIndex(0); // start on the upload page

    QVBoxLayout *outerLayout = new QVBoxLayout(this);
    outerLayout->addWidget(stack);
}

QWidget* MainWindow::buildUploadPage()
{
    // ---- the teal "card" that holds everything ----
    QFrame *card = new QFrame;
    card->setStyleSheet("background-color: #3cbcb8; border-radius: 25px;");

    QVBoxLayout *cardLayout = new QVBoxLayout(card);
    cardLayout->setContentsMargins(30, 30, 30, 30);

    // ---- logo text at the top ----
    QLabel *logo = new QLabel("Chitikka");
    logo->setAlignment(Qt::AlignCenter);
    logo->setStyleSheet("color: #2323e0; font-size: 28px; font-weight: bold;");
    cardLayout->addWidget(logo);

    // ---- middle row: upload box (left) + right column ----
    QHBoxLayout *middleRow = new QHBoxLayout;

    // left side: photo upload box
    uploadBoxLabel = new QLabel("Upload Your Photo");
    uploadBoxLabel->setAlignment(Qt::AlignCenter);
    uploadBoxLabel->setMinimumSize(320, 320);
    uploadBoxLabel->setStyleSheet(
        "background-color: #e9eeee; color: #333; border-radius: 6px; font-size: 15px;"
    );
    uploadBoxLabel->setCursor(Qt::PointingHandCursor);
    // make the label clickable by catching mouse events isn't built in,
    // so we just put a button under it for now - simplest option for a first pass
    QPushButton *chooseButton = new QPushButton("Click to choose photo");
    connect(chooseButton, &QPushButton::clicked, this, &MainWindow::onUploadBoxClicked);

    QVBoxLayout *leftCol = new QVBoxLayout;
    leftCol->addWidget(uploadBoxLabel);
    leftCol->addWidget(chooseButton);

    // right side: hair type references, hair type input, logo box
    QVBoxLayout *rightCol = new QVBoxLayout;

    QLabel *hairRefBox = makeBox("Hair Type References", "#f4f4f4", "#333", 130);
    // TODO: replace this box with actual example images
    // (straight / wavy / curly / coily) once we have them

    hairTypeInput = new QLineEdit;
    hairTypeInput->setPlaceholderText("Your Hair Type");
    hairTypeInput->setAlignment(Qt::AlignCenter);
    hairTypeInput->setStyleSheet(
        "background-color: #f4f4f4; border-radius: 4px; padding: 8px;"
    );

    QLabel *logoBox = makeBox("Chitikka Logo", "#f4f4f4", "#333", 130);
    // TODO: swap this for the real logo image

    rightCol->addWidget(hairRefBox);
    rightCol->addWidget(hairTypeInput);
    rightCol->addWidget(logoBox);

    middleRow->addLayout(leftCol, 3);
    middleRow->addLayout(rightCol, 2);
    cardLayout->addLayout(middleRow);

    // ---- submit button ----
    submitButton = new QPushButton("SUBMIT");
    submitButton->setMinimumHeight(50);
    submitButton->setStyleSheet(
        "background-color: #2f5c46; color: white; font-weight: bold; "
        "font-size: 16px; border-radius: 6px;"
    );
    connect(submitButton, &QPushButton::clicked, this, &MainWindow::onSubmitClicked);

    cardLayout->addSpacing(15);
    cardLayout->addWidget(submitButton);

    return card;
}

QWidget* MainWindow::buildResultsPage()
{
    QFrame *card = new QFrame;
    card->setStyleSheet("background-color: #3cbcb8; border-radius: 25px;");

    QVBoxLayout *cardLayout = new QVBoxLayout(card);
    cardLayout->setContentsMargins(30, 30, 30, 30);

    QLabel *logo = new QLabel("Chitikka");
    logo->setAlignment(Qt::AlignCenter);
    logo->setStyleSheet("color: #2323e0; font-size: 28px; font-weight: bold;");
    cardLayout->addWidget(logo);

    // face shape result box
    faceShapeLabel = makeBox("Your Face Shape", "#2f5c46", "#ddd", 100);
    faceShapeLabel->setStyleSheet(
        faceShapeLabel->styleSheet() + "font-size: 16px;"
    );
    cardLayout->addWidget(faceShapeLabel);

    // recommended styles + photo references, side by side
    QHBoxLayout *resultsRow = new QHBoxLayout;

    QVBoxLayout *stylesCol = new QVBoxLayout;
    QLabel *stylesTitle = new QLabel("Recommended Styles");
    stylesTitle->setStyleSheet("font-weight: bold; color: #103c33;");
    stylesCol->addWidget(stylesTitle);
    stylesCol->addWidget(makeBox("Style 1", "#d6f3ee", "#1c4b45", 55));
    stylesCol->addWidget(makeBox("Style 2", "#d6f3ee", "#1c4b45", 55));
    stylesCol->addWidget(makeBox("Style 3", "#d6f3ee", "#1c4b45", 55));
    // TODO: these 3 boxes should be filled in with the actual
    // recommended hairstyle names / thumbnails from the database,
    // based on the face shape that was detected

    QVBoxLayout *refsCol = new QVBoxLayout;
    QLabel *refsTitle = new QLabel("Photo References");
    refsTitle->setStyleSheet("font-weight: bold; color: #103c33;");
    refsCol->addWidget(refsTitle);
    refsCol->addWidget(makeBox("Reference 1", "#e6e6e6", "#333", 55));
    refsCol->addWidget(makeBox("Reference 2", "#e6e6e6", "#333", 55));
    refsCol->addWidget(makeBox("Reference 3", "#e6e6e6", "#333", 55));
    // TODO: these should show actual reference photos matching
    // the recommended styles above

    resultsRow->addLayout(stylesCol);
    resultsRow->addLayout(refsCol);
    cardLayout->addLayout(resultsRow);

    // styling tips box
    QLabel *tipsTitle = new QLabel("Styling Tips");
    tipsTitle->setStyleSheet("font-weight: bold; color: #103c33;");
    cardLayout->addWidget(tipsTitle);

    tipsLabel = new QLabel("");
    tipsLabel->setWordWrap(true);
    tipsLabel->setMinimumHeight(100);
    tipsLabel->setAlignment(Qt::AlignTop | Qt::AlignLeft);
    tipsLabel->setStyleSheet(
        "background-color: #fbf8f1; color: #333; border-radius: 6px; padding: 10px;"
    );
    cardLayout->addWidget(tipsLabel);

    // back button
    backButton = new QPushButton("<- Try another photo");
    backButton->setFlat(true);
    backButton->setStyleSheet("color: #103c33; text-decoration: underline; border: none;");
    backButton->setCursor(Qt::PointingHandCursor);
    connect(backButton, &QPushButton::clicked, this, &MainWindow::onBackClicked);
    cardLayout->addWidget(backButton, 0, Qt::AlignLeft);

    return card;
}

void MainWindow::onUploadBoxClicked()
{
    QString path = QFileDialog::getOpenFileName(
        this, "Choose a photo", QString(), "Images (*.png *.jpg *.jpeg)"
    );

    if (path.isEmpty())
        return;

    chosenPhotoPath = path;

    QPixmap pixmap(path);
    uploadBoxLabel->setPixmap(
        pixmap.scaled(uploadBoxLabel->size(), Qt::KeepAspectRatio, Qt::SmoothTransformation)
    );
}

void MainWindow::onSubmitClicked()
{
    // TODO (Person 1 - CV/ML lead): send chosenPhotoPath to the
    // face detection + landmark model here, get back landmark
    // coordinates

    // TODO (Person 1): calculate face ratios from the landmarks
    // and compare against the average face shape data to get
    // the predicted face shape (oval / round / square / heart /
    // diamond / oblong)

    // TODO (Person 2 - data/recommendation lead): use the
    // predicted face shape to look up matching hairstyles and
    // styling tips from the hairstyle database

    // for now, just fake it so the UI can be shown/demoed:
    faceShapeLabel->setText("Your Face Shape: Oval (placeholder)");
    tipsLabel->setText(
        "Styling tips will show up here once the recommendation logic is connected."
    );

    stack->setCurrentIndex(1); // go to results page
}

void MainWindow::onBackClicked()
{
    stack->setCurrentIndex(0); // go back to upload page
}
