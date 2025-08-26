#include <QApplication>
#include <QPushButton>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QProcess>
#include <QWidget>
#include <QTimer>
#include <QString>
#include <QLineEdit>
#include <QScreen>

int countdown_time = 10;

void updateTimer(QLabel* label)
{
    countdown_time--;

    QString newLabel = QString("CD: %1 seconds").arg(countdown_time);
    label->setText(newLabel);

    if (countdown_time > 0) {
        QTimer::singleShot(1000, label->parentWidget(), [label]() { updateTimer(label); });
    }
}

void openNewWindow()
{
    QWidget *window = new QWidget;
    window->setWindowTitle("Qt Hallo Welt");

    QVBoxLayout *layout = new QVBoxLayout(window);

    QLabel *labelWatering = new QLabel("Bewässerung läuft", window);
    labelWatering->setAlignment(Qt::AlignCenter);
    labelWatering->setFixedHeight(400);
    layout->addWidget(labelWatering);

    QLabel *labelCountdown = new QLabel(QString("CD: %1 seconds").arg(countdown_time), window);
    labelCountdown->setAlignment(Qt::AlignCenter);
    labelCountdown->setFixedHeight(100);
    layout->addWidget(labelCountdown);

    QPushButton *buttonStop = new QPushButton("Stop", window);
    layout->addWidget(buttonStop);

    QObject::connect(buttonStop, &QPushButton::clicked, []() {
        countdown_time = 0;
    });

    QTimer::singleShot(1000, window, [labelCountdown]() { updateTimer(labelCountdown); });

    window->setLayout(layout);
    window->show();
}

void Profile()
{
    QWidget *window1 = new QWidget;
    window1->setWindowTitle("Profil erstellen");

    QVBoxLayout *layout = new QVBoxLayout(window1);

    QLineEdit *Profilname = new QLineEdit(window1);
    Profilname->setAlignment(Qt::AlignCenter);
    Profilname->setFixedWidth(200);
    Profilname->setPlaceholderText("Profilname");

    QPushButton *saveButton = new QPushButton("Save", window1);

    QLabel *WT = new QLabel("WT: ", window1);
    WT->setAlignment(Qt::AlignCenter);
    WT->setFixedHeight(30);

    QLineEdit *Days = new QLineEdit(window1);
    Days->setAlignment(Qt::AlignCenter);
    Days->setFixedWidth(200);
    Days->setPlaceholderText("Mo - So");

    QLabel *Z = new QLabel("Z: ", window1);
    Z->setAlignment(Qt::AlignCenter);
    Z->setFixedHeight(30);

    QLineEdit *Time = new QLineEdit(window1);
    Time->setAlignment(Qt::AlignCenter);
    Time->setFixedWidth(200);
    Time->setPlaceholderText("0 - 23");

    QLabel *Modul = new QLabel("Modul: ", window1);
    Modul->setAlignment(Qt::AlignCenter);
    Modul->setFixedHeight(30);

    QLineEdit *Mod = new QLineEdit(window1);
    Mod->setAlignment(Qt::AlignCenter);
    Mod->setFixedWidth(200);

    QLabel *BWZ = new QLabel("BWZ: ", window1);
    BWZ->setAlignment(Qt::AlignCenter);
    BWZ->setFixedHeight(30);

    QLineEdit *Time2 = new QLineEdit(window1);
    Time2->setAlignment(Qt::AlignCenter);
    Time2->setFixedWidth(200);
    Time2->setPlaceholderText("1 - 20");

    layout->addWidget(Profilname);
    layout->addWidget(saveButton);
    layout->addWidget(WT);
    layout->addWidget(Days);
    layout->addWidget(Z);
    layout->addWidget(Time);
    layout->addWidget(Modul);
    layout->addWidget(Mod);
    layout->addWidget(BWZ);
    layout->addWidget(Time2);

    window1->setLayout(layout);
    window1->show();
}

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    QWidget window;
    window.setWindowTitle("Qt Hallo Welt");

    // Maximalgröße des Bildschirms ermitteln
    QScreen *screen = QGuiApplication::primaryScreen();
    QRect screenGeometry = screen->geometry();
    int screenWidth = screenGeometry.width();
    int screenHeight = screenGeometry.height();

    // Fenster auf maximale Größe setzen
    window.resize(screenWidth, screenHeight);

    QLabel firstLabel("Kaguya", &window);
    firstLabel.setAlignment(Qt::AlignCenter);
    firstLabel.setGeometry(0, 0, screenWidth, 50);

    int buttonWidth = 100;
    int buttonHeight = 40;

    QPushButton buttonSelectPlant("Pflanze Wählen", &window);
    buttonSelectPlant.setFixedSize(buttonWidth, buttonHeight);
    buttonSelectPlant.move(screenWidth - buttonWidth - 10, 200);

    QPushButton buttonCreateProfile("Profil erstellen", &window);
    buttonCreateProfile.setFixedSize(buttonWidth, buttonHeight);
    buttonCreateProfile.move(screenWidth - buttonWidth - 10, 310);
    QObject::connect(&buttonCreateProfile, &QPushButton::clicked, Profile);

    QPushButton buttonTen("10", &window);
    buttonTen.setFixedSize(buttonWidth, buttonHeight);
    buttonTen.move(screenWidth - buttonWidth - 10, 420);

    QPushButton buttonStart("Start", &window);
    buttonStart.setFixedSize(buttonWidth, buttonHeight);
    buttonStart.move(screenWidth - buttonWidth - 10, 530);
    QObject::connect(&buttonStart, &QPushButton::clicked, openNewWindow);

    int labelWidth = screenWidth / 7;
    QLabel labelMonday("Montag", &window);
    labelMonday.setGeometry(0, 50, labelWidth, 200);

    QLabel labelTuesday("Dienstag", &window);
    labelTuesday.setGeometry(labelWidth, 50, labelWidth, 200);

    QLabel labelWednesday("Mittwoch", &window);
    labelWednesday.setGeometry(labelWidth * 2, 50, labelWidth, 200);

    QLabel labelThursday("Donnerstag", &window);
    labelThursday.setGeometry(labelWidth * 3, 50, labelWidth, 200);

    QLabel labelFriday("Freitag", &window);
    labelFriday.setGeometry(labelWidth * 4, 50, labelWidth, 200);

    QLabel labelSaturday("Samstag", &window);
    labelSaturday.setGeometry(labelWidth * 5, 50, labelWidth, 200);

    QLabel labelSunday("Sonntag", &window);
    labelSunday.setGeometry(labelWidth * 6, 50, labelWidth, 200);

    window.show();

    return app.exec();
}

