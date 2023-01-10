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
    this->resize(parent->width()-((parent->parentWidget()->width() - (this->screen()->size().width() * 7 / 40)) / 60), parent->height() * 6 / 10);
    this->move(QPoint(0, 0));
}

ChatBox::~ChatBox() {};

void ChatBox::speak(QString abcd,int pixelSize, QColor color, bool workOrPersonal)
{
    chat = new Chat(this, abcd, pixelSize, color, workOrPersonal);
    chat->show();
    QTimer* pTimer = new QTimer(this);
    pTimer->setSingleShot(true);
    pTimer->start(5000);
    connect(pTimer, &QTimer::timeout, this, &ChatBox::silence);
}

void ChatBox::silence() {
    delete chat;
}

Chat::Chat(QFrame* parent, QString abcd, int pixelSize, QColor color, bool workOrPersonal) {
    int lineNumber;
    this->setParent(parent);
    if (workOrPersonal==true) {
        ABCD = QString("下一个任务:\n「");
        ABCD.append(abcd);
        ABCD.append("」\n马上就要开始啦!\n请做好准备吧！");
        lineNumber = (abcd.length()*pixelSize)/(parent->width() - screen()->size().width() / 35) + 4;
    }
    else {
        ABCD.append("  ");
        ABCD.append(abcd);
        lineNumber = (abcd.length() * pixelSize) / (parent->width() - screen()->size().width() / 35) + 1;
    }
    COLOR = color;  
    PIXELSIZE = pixelSize;
    this->resize(parent->width(), screen()->size().width() / 35 + lineNumber * pixelSize / 4 * 5 + screen()->size().width() / 40 - screen()->size().width() / 100);
    this->move(QPoint(0, parent->height()-(screen()->size().width() / 35 + lineNumber * pixelSize / 4 * 5 + screen()->size().width() / 40 - screen()->size().width() / 100)));
    /*this->setStyleSheet("background:red");*/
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
    QRectF rect(screen()->size().width() / 100, screen()->size().width() / 100, this->width() - screen()->size().width() / 50, this->height() - screen()->size().width() / 40 - screen()->size().width() / 100);
    QRectF rectT(screen()->size().width() / 70, screen()->size().width() / 70, this->width() - screen()->size().width() / 35, this->height() - screen()->size().width() / 40 - screen()->size().width() / 35 + screen()->size().width() / 100);
    painter.drawRoundedRect(rect, screen()->size().width() / 100, screen()->size().width() / 100);
    QPointF points[3];
    QLine line;
    if (mainWindow->LorR) {
        points[0] = QPointF(screen()->size().width() / 100 * 5, this->height() - screen()->size().width() / 40);
        points[1] = QPointF(screen()->size().width() / 100 * 3, this->height() - screen()->size().width() / 100);
        points[2] = QPointF(screen()->size().width() / 100 * 4, this->height() - screen()->size().width() / 40);
        line = QLine(QPoint(screen()->size().width() / 100 * 5 - 3, this->height() - screen()->size().width() / 40), QPoint(screen()->size().width() / 100 * 4 + 2, this->height() - screen()->size().width() / 40));
    }
    else {
        points[0] = QPointF(this->width() - screen()->size().width() / 100 * 5, this->height() - screen()->size().width() / 40);
        points[1] = QPointF(this->width() - screen()->size().width() / 100 * 3, this->height() - screen()->size().width() / 100);
        points[2] = QPointF(this->width() - screen()->size().width() / 100 * 4, this->height() - screen()->size().width() / 40);
        line = QLine(QPoint(this->width() - screen()->size().width() / 100 * 5 + 3, this->height() - screen()->size().width() / 40), QPoint(this->width() - screen()->size().width() / 100 * 4 - 2, this->height() - screen()->size().width() / 40));
    }
    painter.drawPolygon(points, 3);
    pen.setColor(COLOR);
    painter.setPen(pen);
    painter.drawLine(line);
    pen.setColor(Qt::black);
    painter.setPen(pen);
    QFont font;
    font.setFamily("Smiley Sans");
    font.setPixelSize(PIXELSIZE);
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