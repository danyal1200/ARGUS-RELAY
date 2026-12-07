#include <QApplication>
#include <QWidget>
#include <QFrame>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QSpinBox>
#include <QSlider>
#include <QPushButton>
#include <QPlainTextEdit>
#include <QTabWidget>
#include <QProgressBar>
#include <QClipboard>
#include <QPainter>
#include <QConicalGradient>
#include <QTimer>
#include <string>
#include <vector>
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <algorithm>
using namespace std;

// ---------------- Caesar logic (unchanged) ----------------
class CaesarCipher
{
private:
    int shift;

    string rotate(string text, int s)
    {
        for (char &c : text)
        {
            if (isupper(c))
                c = 'A' + (c - 'A' + s) % 26;
            else if (islower(c))
                c = 'a' + (c - 'a' + s) % 26;
        }
        return text;
    }

public:
    CaesarCipher(int s)
    {
        shift = ((s % 26) + 26) % 26;
    }

    string encrypt(string text) { return rotate(text, shift); }
    string decrypt(string text) { return rotate(text, 26 - shift); }
};

// ---------------- Look and feel ----------------
const char *STYLE = R"CSS(
QWidget {
    background-color: #0b1220;
    color: #d6e2f0;
    font-family: 'DejaVu Sans Mono', 'Ubuntu Mono', monospace;
    font-size: 14px;
}
QLabel { background: transparent; }
QFrame#header {
    background: qlineargradient(x1:0, y1:0, x2:1, y2:1, stop:0 #0f3350, stop:1 #0b1220);
    border: 1px solid #1f3352;
    border-radius: 14px;
}
QFrame#card {
    background-color: #0f1a2e;
    border: 1px solid #1f3352;
    border-radius: 12px;
}
QLabel#title    { font-size: 28px; font-weight: bold; color: #00e5a0; }
QLabel#subtitle { font-size: 12px; color: #8fa5c2; }
QLabel#badge    { font-size: 12px; font-weight: bold; color: #00e5a0; }
QLabel#section  { font-size: 11px; font-weight: bold; color: #6b7f99; }
QLabel#status   { font-size: 12px; color: #6b7f99; }

QTabWidget::pane { border: none; }
QTabBar::tab {
    background: #0f1a2e;
    color: #6b7f99;
    padding: 10px 26px;
    margin-right: 6px;
    border-radius: 8px;
    font-weight: bold;
}
QTabBar::tab:selected { background: #00b37a; color: #0b1220; }
QTabBar::tab:hover:!selected { background: #1b3157; color: #d6e2f0; }

QLineEdit, QSpinBox {
    background-color: #111b2e;
    border: 1px solid #1f3352;
    border-radius: 8px;
    padding: 10px;
    selection-background-color: #00e5a0;
    selection-color: #0b1220;
}
QLineEdit:focus, QSpinBox:focus { border: 1px solid #00e5a0; }

QSlider::groove:horizontal { height: 6px; background: #1f3352; border-radius: 3px; }
QSlider::sub-page:horizontal { background: #00e5a0; border-radius: 3px; }
QSlider::handle:horizontal {
    background: #00e5a0; width: 18px; height: 18px;
    margin: -6px 0; border-radius: 9px;
}

QPushButton {
    background-color: #14233d;
    border: 1px solid #1f3352;
    border-radius: 8px;
    padding: 11px 16px;
    font-weight: bold;
}
QPushButton:hover   { background-color: #1b3157; border: 1px solid #00e5a0; }
QPushButton:pressed { background-color: #00e5a0; color: #0b1220; }
QPushButton#encrypt { background-color: #00b37a; color: #0b1220; border: none; }
QPushButton#encrypt:hover { background-color: #00e5a0; }
QPushButton#attack {
    background-color: #3a1620;
    border: 1px solid #7a2a3d;
    color: #ff6b81;
}
QPushButton#attack:hover { background-color: #55202f; border: 1px solid #ff6b81; }

QPlainTextEdit {
    background-color: #070c16;
    border: 1px solid #1f3352;
    border-radius: 8px;
    padding: 10px;
    color: #00e5a0;
}
QProgressBar {
    background-color: #111b2e;
    border: 1px solid #1f3352;
    border-radius: 6px;
    max-height: 12px;
}
QProgressBar::chunk { background-color: #ff6b81; border-radius: 5px; }
)CSS";

// ---------------- Animated radar (preview of the final project) ----------------
class RadarWidget : public QWidget
{
private:
    struct Blip
    {
        double angle;
        double dist;
        int type;
    }; // type 0 friendly, 1 suspicious, 2 hostile
    vector<Blip> blips;
    double sweep = 0;
    const double PI = 3.14159265358979;

public:
    RadarWidget(QWidget *parent = nullptr) : QWidget(parent)
    {
        setMinimumSize(320, 320);

        for (int i = 0; i < 9; i++)
        {
            Blip b;
            b.angle = (rand() % 628) / 100.0;
            b.dist = 0.25 + (rand() % 70) / 100.0;
            int roll = rand() % 10;
            b.type = (roll < 5) ? 0 : (roll < 8 ? 1 : 2);
            blips.push_back(b);
        }

        QTimer *timer = new QTimer(this);
        connect(timer, &QTimer::timeout, this, [this]()
                {
            sweep += 0.04;
            if (sweep >= 2 * PI) sweep -= 2 * PI;
            update(); });
        timer->start(30);
    }

protected:
    void paintEvent(QPaintEvent *) override
    {
        QPainter p(this);
        p.setRenderHint(QPainter::Antialiasing);

        QPointF c(width() / 2.0, height() / 2.0);
        double R = min(width(), height()) / 2.0 - 10;

        // Background disc and rings
        p.setBrush(QColor("#070c16"));
        p.setPen(QPen(QColor("#1f3352"), 2));
        p.drawEllipse(c, R, R);

        p.setBrush(Qt::NoBrush);
        p.setPen(QPen(QColor("#12304a"), 1));
        for (int i = 1; i <= 3; i++)
            p.drawEllipse(c, R * i / 4.0, R * i / 4.0);
        p.drawLine(QPointF(c.x() - R, c.y()), QPointF(c.x() + R, c.y()));
        p.drawLine(QPointF(c.x(), c.y() - R), QPointF(c.x(), c.y() + R));

        // Sweep trail
        double sweepDeg = sweep * 180.0 / PI;
        QConicalGradient g(c, -sweepDeg);
        g.setColorAt(0.0, QColor(0, 229, 160, 150));
        g.setColorAt(0.12, QColor(0, 229, 160, 0));
        g.setColorAt(1.0, QColor(0, 229, 160, 0));
        p.setPen(Qt::NoPen);
        p.setBrush(g);
        p.drawEllipse(c, R, R);

        // Sweep line
        p.setPen(QPen(QColor("#00e5a0"), 2));
        p.drawLine(c, QPointF(c.x() + R * cos(sweep), c.y() + R * sin(sweep)));

        // Blips: bright right after the sweep passes, then fade
        for (const Blip &b : blips)
        {
            double diff = fmod(sweep - b.angle + 2 * PI, 2 * PI);
            double alpha = max(0.0, 1.0 - diff / (2 * PI));

            QColor col = (b.type == 0)   ? QColor(0, 229, 160)
                         : (b.type == 1) ? QColor(255, 193, 7)
                                         : QColor(255, 71, 87);
            col.setAlphaF(alpha);

            QPointF pos(c.x() + R * b.dist * cos(b.angle),
                        c.y() + R * b.dist * sin(b.angle));
            p.setPen(Qt::NoPen);
            p.setBrush(col);
            p.drawEllipse(pos, 6, 6);
        }
    }
};

QFrame *makeCard()
{
    QFrame *card = new QFrame;
    card->setObjectName("card");
    return card;
}

QLabel *makeSection(const QString &text)
{
    QLabel *l = new QLabel(text);
    l->setObjectName("section");
    return l;
}

int main(int argc, char *argv[])
{
    srand(time(nullptr));
    QApplication app(argc, argv);
    app.setStyleSheet(STYLE);

    QWidget window;
    window.setWindowTitle("Argus Relay");
    window.resize(620, 760);

    QVBoxLayout *root = new QVBoxLayout(&window);
    root->setContentsMargins(20, 20, 20, 16);
    root->setSpacing(14);

    // ----- Header -----
    QFrame *header = new QFrame;
    header->setObjectName("header");
    QVBoxLayout *h = new QVBoxLayout(header);
    h->setContentsMargins(20, 16, 20, 16);
    h->setSpacing(2);

    QLabel *title = new QLabel("ARGUS RELAY");
    title->setObjectName("title");
    title->setAlignment(Qt::AlignCenter);
    QLabel *subtitle = new QLabel("Real-Time Encrypted Communication & Intrusion Detection");
    subtitle->setObjectName("subtitle");
    subtitle->setAlignment(Qt::AlignCenter);
    QLabel *badge = new QLabel("● SYSTEM ONLINE");
    badge->setObjectName("badge");
    badge->setAlignment(Qt::AlignCenter);

    h->addWidget(title);
    h->addWidget(subtitle);
    h->addWidget(badge);

    QLabel *status = new QLabel("STATUS: READY");
    status->setObjectName("status");

    // ================= TAB 1: ENCRYPT =================
    QWidget *tab1 = new QWidget;
    QVBoxLayout *t1 = new QVBoxLayout(tab1);
    t1->setContentsMargins(0, 12, 0, 0);

    QFrame *card1 = makeCard();
    QVBoxLayout *c1 = new QVBoxLayout(card1);
    c1->setContentsMargins(18, 18, 18, 18);
    c1->setSpacing(10);

    QLineEdit *input = new QLineEdit;
    input->setPlaceholderText("Type your message here...");

    QSlider *slider = new QSlider(Qt::Horizontal);
    slider->setRange(1, 25);
    slider->setValue(3);
    QSpinBox *shiftBox = new QSpinBox;
    shiftBox->setRange(1, 25);
    shiftBox->setValue(3);
    QObject::connect(slider, &QSlider::valueChanged, shiftBox, &QSpinBox::setValue);
    QObject::connect(shiftBox, QOverload<int>::of(&QSpinBox::valueChanged), slider, &QSlider::setValue);

    QHBoxLayout *keyRow = new QHBoxLayout;
    keyRow->addWidget(slider, 1);
    keyRow->addWidget(shiftBox);

    QPushButton *encryptBtn = new QPushButton("ENCRYPT");
    encryptBtn->setObjectName("encrypt");
    QPushButton *decryptBtn = new QPushButton("DECRYPT");
    QHBoxLayout *buttonRow = new QHBoxLayout;
    buttonRow->addWidget(encryptBtn);
    buttonRow->addWidget(decryptBtn);

    QPlainTextEdit *output = new QPlainTextEdit;
    output->setReadOnly(true);
    output->setPlaceholderText("Output appears here...");

    QPushButton *copyBtn = new QPushButton("Copy output");
    QPushButton *clearBtn = new QPushButton("Clear");
    QHBoxLayout *utilRow = new QHBoxLayout;
    utilRow->addWidget(copyBtn);
    utilRow->addWidget(clearBtn);

    c1->addWidget(makeSection("MESSAGE"));
    c1->addWidget(input);
    c1->addWidget(makeSection("SECRET KEY (SHIFT)"));
    c1->addLayout(keyRow);
    c1->addLayout(buttonRow);
    c1->addWidget(makeSection("OUTPUT"));
    c1->addWidget(output);
    c1->addLayout(utilRow);
    t1->addWidget(card1);

    // ================= TAB 2: CODEBREAKER =================
    QWidget *tab2 = new QWidget;
    QVBoxLayout *t2 = new QVBoxLayout(tab2);
    t2->setContentsMargins(0, 12, 0, 0);

    QFrame *card2 = makeCard();
    QVBoxLayout *c2 = new QVBoxLayout(card2);
    c2->setContentsMargins(18, 18, 18, 18);
    c2->setSpacing(10);

    QLineEdit *crackInput = new QLineEdit;
    crackInput->setPlaceholderText("Paste intercepted encrypted text here...");

    QPushButton *attackBtn = new QPushButton("LAUNCH ATTACK: try all 25 keys");
    attackBtn->setObjectName("attack");

    QProgressBar *progress = new QProgressBar;
    progress->setRange(0, 25);
    progress->setValue(0);
    progress->setTextVisible(false);

    QPlainTextEdit *crackOutput = new QPlainTextEdit;
    crackOutput->setReadOnly(true);
    crackOutput->setPlaceholderText("Attack results appear here...");

    c2->addWidget(makeSection("INTERCEPTED MESSAGE"));
    c2->addWidget(crackInput);
    c2->addWidget(attackBtn);
    c2->addWidget(progress);
    c2->addWidget(makeSection("ATTACK LOG"));
    c2->addWidget(crackOutput);
    t2->addWidget(card2);

    // ================= TAB 3: RADAR =================
    QWidget *tab3 = new QWidget;
    QVBoxLayout *t3 = new QVBoxLayout(tab3);
    t3->setContentsMargins(0, 12, 0, 0);

    QFrame *card3 = makeCard();
    QVBoxLayout *c3 = new QVBoxLayout(card3);
    c3->setContentsMargins(18, 18, 18, 18);
    c3->setSpacing(10);

    RadarWidget *radar = new RadarWidget;

    QLabel *legend = new QLabel(
        "<span style='color:#00e5a0'>● Friendly</span> &nbsp;&nbsp; "
        "<span style='color:#ffc107'>● Suspicious</span> &nbsp;&nbsp; "
        "<span style='color:#ff4757'>● Hostile</span>");
    legend->setAlignment(Qt::AlignCenter);

    QLabel *note = new QLabel("Preview only. In the final version, each blip will be a real connection attempt.");
    note->setObjectName("status");
    note->setAlignment(Qt::AlignCenter);
    note->setWordWrap(true);

    c3->addWidget(radar, 1);
    c3->addWidget(legend);
    c3->addWidget(note);
    t3->addWidget(card3);

    // ----- Tabs -----
    QTabWidget *tabs = new QTabWidget;
    tabs->setDocumentMode(true);
    tabs->addTab(tab1, "ENCRYPT");
    tabs->addTab(tab2, "CODEBREAKER");
    tabs->addTab(tab3, "RADAR");

    root->addWidget(header);
    root->addWidget(tabs, 1);
    root->addWidget(status);

    // ================= Button logic =================
    QObject::connect(encryptBtn, &QPushButton::clicked, [=]()
                     {
        CaesarCipher cipher(shiftBox->value());
        string result = cipher.encrypt(input->text().toStdString());
        output->setPlainText(QString::fromStdString(result));
        status->setText("STATUS: message encrypted with key " + QString::number(shiftBox->value())); });

    QObject::connect(decryptBtn, &QPushButton::clicked, [=]()
                     {
        CaesarCipher cipher(shiftBox->value());
        string result = cipher.decrypt(input->text().toStdString());
        output->setPlainText(QString::fromStdString(result));
        status->setText("STATUS: message decrypted with key " + QString::number(shiftBox->value())); });

    QObject::connect(copyBtn, &QPushButton::clicked, [=]()
                     {
        QApplication::clipboard()->setText(output->toPlainText());
        status->setText("STATUS: output copied to clipboard"); });

    QObject::connect(clearBtn, &QPushButton::clicked, [=]()
                     {
        input->clear();
        output->clear();
        status->setText("STATUS: READY"); });

    // Codebreaker: reveals one attempt every 120 ms, like a live attack
    QTimer *attackTimer = new QTimer(&window);
    int *step = new int(0);

    QObject::connect(attackBtn, &QPushButton::clicked, [=]()
                     {
        crackOutput->clear();
        progress->setValue(0);
        *step = 0;
        attackTimer->start(120);
        status->setText("STATUS: attack in progress..."); });

    QObject::connect(attackTimer, &QTimer::timeout, [=]()
                     {
        (*step)++;
        CaesarCipher attempt(*step);
        string text = crackInput->text().toStdString();
        crackOutput->appendPlainText(
            "Key " + QString::number(*step).rightJustified(2) + ": "
            + QString::fromStdString(attempt.decrypt(text)));
        progress->setValue(*step);

        if (*step >= 25) {
            attackTimer->stop();
            status->setText("STATUS: all 25 keys tried. One line is readable. Caesar is broken.");
        } });

    window.show();
    return app.exec();
}