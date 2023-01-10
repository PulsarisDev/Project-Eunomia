#include "../EunomiaMain/DeskPet.h"
#include "../EunomiaMain/EunomiaMainWindow.h"

Edge::Edge(QFrame* parent) {
    this->setParent(parent);
    this->resize((parent->parentWidget()->width() - (this->screen()->size().width() * 7 / 40)) / 60, parent->height());
    this->move(QPoint(parent->width() - ((parent->parentWidget()->width() - (this->screen()->size().width() * 7 / 40)) / 60), 0));
    this->setStyleSheet("background-color:qlineargradient(x1:1 , y1:0 , x2:0 , y2:0,stop:0 rgba(0, 0, 0, 0.35),stop : 1  rgba(0, 0, 0, 0)); ");
    this->setObjectName("shadow");
}

Edge::~Edge() {}

ChatBox::ChatBox(QFrame* parent) {
    this->setParent(parent);
    this->resize(this->screen()->size().width() / 8, this->screen()->size().width() / 11);
    this->move(QPoint(0, parent->height() * 7 / 16));
}

ChatBox::~ChatBox() {};

void ChatBox::speak(QString abcd, QColor color, bool workOrPersonal)
{
    chat = new Chat(this, abcd, color, workOrPersonal);
    chat->show();
    QTimer* pTimer = new QTimer(this);
    pTimer->setSingleShot(true);
    pTimer->start(5000);
    connect(pTimer, &QTimer::timeout, this, &ChatBox::silence);
}

void ChatBox::silence() {
    delete chat;
}

Chat::Chat(QFrame* parent, QString abcd, QColor color, bool workOrPersonal) {
    this->setParent(parent);
    this->resize(parent->width(), parent->height());
    this->move(QPoint(0, 0));
    if (workOrPersonal==true) {
        ABCD = QString("下一个任务:\n「");
        ABCD.append(abcd);
        ABCD.append("」\n马上就要开始啦!\n请做好准备吧！");
    }
    else {
        ABCD = abcd;
    }
    COLOR = color;
}

Chat::~Chat() {};

void Chat::paintEvent(QPaintEvent*)
{
    EunomiaMainWindow* mainWindow = (EunomiaMainWindow*)parentWidget()->parentWidget()->parentWidget();
    QPainter painter(this);
    QPen pen(QColor(66, 66, 66, 255), 2, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    QBrush brush(COLOR, Qt::SolidPattern);
    painter.setBrush(brush);
    painter.setPen(pen);
    QRectF rect(10, 10, this->width() - 20, this->height() - 60);
    QRectF rectT(20, 20, this->width() - 30, this->height() - 80);
    painter.drawRoundedRect(rect, 20, 20);
    QPointF points[3];
    QLine line;
    if (mainWindow->LorR) {
        points[0] = QPointF(60, this->height() - 50);
        points[1] = QPointF(110, this->height() - 50);
        points[2] = QPointF(50, this->height() - 10);
        line = QLine(QPoint(107, this->height() - 50), QPoint(61, this->height() - 50));
    }
    else {
        points[0] = QPointF(this->width() - 50, this->height() - 50);
        points[1] = QPointF(this->width() - 100, this->height() - 50);
        points[2] = QPointF(this->width() - 30, this->height() - 10);
        line = QLine(QPoint(this->width() - 97, this->height() - 50), QPoint(this->width() - 51, this->height() - 50));
    }
    painter.drawPolygon(points, 3);
    pen.setColor(COLOR);
    painter.setPen(pen);
    painter.drawLine(line);
    pen.setColor(Qt::black);
    painter.setPen(pen);
    QFont font;
    font.setFamily("Microsoft YaHei");
    font.setPointSize(10);
    font.setLetterSpacing(QFont::AbsoluteSpacing, 2);
    painter.setFont(font);
    painter.drawText(rectT, Qt::TextWordWrap, ABCD);
}

DeskPet::DeskPet(QFrame* parent) {
    this->setParent(parent);
    this->resize(this->screen()->size().width() / 20, this->screen()->size().width() / 10);
    this->move(QPoint(this->screen()->size().width() / 8, parent->height() * 6 / 10));
    this->setObjectName("deskpet");
    this->setStyleSheet("border-image:url(sider/side-avatar-right-smile-0.png)");
    setMouseTracking(true);
    pTimer = new QTimer(this);
    pTimer->setSingleShot(true);
    pTimer->start(QRandomGenerator::global()->bounded(2000, 3000));
    connect(pTimer, &QTimer::timeout, this, &DeskPet::blink);
}

DeskPet::~DeskPet() {}

void DeskPet::blink() {
    if (!mousePress) {
        EunomiaMainWindow* mainWindow = (EunomiaMainWindow*)parentWidget()->parentWidget();
        if (!ifSpeak) {
            if (!mainWindow->LorR) this->setStyleSheet("border-image:url(sider/side-avatar-right-smile-1.png)");
            else this->setStyleSheet("border-image:url(sider/side-avatar-left-smile-1.png)");
        }
        else {
            if (!mainWindow->LorR) this->setStyleSheet("border-image:url(sider/side-avatar-right-speak-1.png)");
            else this->setStyleSheet("border-image:url(sider/side-avatar-left-speak-1.png)");
        }
    }
    pTimer = new QTimer(this);
    pTimer->setSingleShot(true);
    pTimer->start(QRandomGenerator::global()->bounded(100, 500));
    connect(pTimer, &QTimer::timeout, this, &DeskPet::openEyes);
}

void DeskPet::openEyes() {
    if (!mousePress) {
        EunomiaMainWindow* mainWindow = (EunomiaMainWindow*)parentWidget()->parentWidget();
        if (!ifSpeak) {
            if (!mainWindow->LorR) this->setStyleSheet("border-image:url(sider/side-avatar-right-smile-0.png)");
            else this->setStyleSheet("border-image:url(sider/side-avatar-left-smile-0.png)");
        }
        else {
            if (!mainWindow->LorR) this->setStyleSheet("border-image:url(sider/side-avatar-right-speak-0.png)");
            else this->setStyleSheet("border-image:url(sider/side-avatar-left-speak-0.png)");
        }
    }
    pTimer = new QTimer(this);
    pTimer->setSingleShot(true);
    pTimer->start(QRandomGenerator::global()->bounded(2000, 3000));
    connect(pTimer, &QTimer::timeout, this, &DeskPet::blink);
}

void DeskPet::mousePressEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton && !mousePress) {
        EunomiaMainWindow* mainWindow = (EunomiaMainWindow*)parentWidget()->parentWidget();
        if (!ifSpeak) {
            if (!mainWindow->LorR) this->setStyleSheet("border-image:url(sider/side-avatar-right-smile-2.png);");
            else this->setStyleSheet("border-image:url(sider/side-avatar-left-smile-2.png)");
        }
        else {
            if (!mainWindow->LorR) this->setStyleSheet("border-image:url(sider/side-avatar-right-speak-2.png);");
            else this->setStyleSheet("border-image:url(sider/side-avatar-left-speak-2.png)");
        }
        mousePress = true;
    }
}

void DeskPet::mouseReleaseEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton && mousePress) {
        EunomiaMainWindow* mainWindow = (EunomiaMainWindow*)parentWidget()->parentWidget();
        if (!ifSpeak) {
            if (!mainWindow->LorR) this->setStyleSheet("border-image:url(sider/side-avatar-right-smile-0.png)");
            else this->setStyleSheet("border-image:url(sider/side-avatar-left-smile-0.png)");
        }
        else {
            if (!mainWindow->LorR) this->setStyleSheet("border-image:url(sider/side-avatar-right-smile-0.png)");
            else this->setStyleSheet("border-image:url(sider/side-avatar-left-smile-0.png)");
        }
        mainWindow->hideMainWindow();
        mousePress = false;
    }
}

void DeskPet::mouseDoubleClickEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton && !ifSpeak) {
        EunomiaMainWindow* mainWindow = (EunomiaMainWindow*)parentWidget()->parentWidget();
        mainWindow->moveMainWindow();
        mousePress = false;
    }
}

BackgroundDeskPetAndEdge::BackgroundDeskPetAndEdge(QMainWindow* parent) {
    this->setParent(parent);
    this->resize(this->screen()->size().width() * 7 / 40, parent->height());
    this->move(0, 0);
    edge = new Edge(this);
    deskPet = new DeskPet(this);
    chatBox = new ChatBox(this);
}
BackgroundDeskPetAndEdge::~BackgroundDeskPetAndEdge() {}