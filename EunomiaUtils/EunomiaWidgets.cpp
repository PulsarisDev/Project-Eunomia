#include "../Window/Window.h"
#include "../EunomiaUtils/EunomiaWidgets.h"
#include "../EunomiaUtils/EunomiaUtils.h"

namespace EunomiaSettings {
	extern QJsonObject SETTING_CONTENT;
}

CurrTimeWidget::CurrTimeWidget(QFrame* parent) {
	this->setParent(parent);
	this->resize(parent->size());
	textLabel = new QLabel(this);
	textLabel->setParent(this);
	textLabel->resize(this->size());
	textLabel->setAlignment(Qt::AlignVCenter | Qt::AlignHCenter);
	textLabel->setText(QTime::currentTime().toString("hh:mm:ss"));
	textLabel->setFont(QFont("Consolas", parent->width() / 6, QFont::Normal));
	startTimer(1000);
}
CurrTimeWidget::~CurrTimeWidget() {}
void CurrTimeWidget::timerEvent(QTimerEvent* event) {
	QTime currTime = QTime::currentTime();
	textLabel->setText(currTime.toString("hh:mm:ss"));
	if (currTime.second() == 0) emit onMinute();
}

TimelineWidget::TimelineWidget(QFrame* parent):
	middleCanvas(nullptr)
{
	this->setParent(parent);
	this->resize(parent->size());
	this->setObjectName("timelineWidget");

	scrollArea = new QScrollArea(this);
	scrollArea->setParent(this);
	scrollArea->resize(this->size());
	scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
	scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
	scrollArea->setFrameShape(QFrame::NoFrame);
	scrollArea->setObjectName("scrollArea");
	scrollArea->setStyleSheet("#scrollArea{background:transparent}");

	scorllAreaWidgetContents = new QWidget();
	scorllAreaWidgetContents->setParent(this);
	scorllAreaWidgetContents->resize(this->width(), this->height());
	scorllAreaWidgetContents->setObjectName("scorllAreaWidgetContents");
	scorllAreaWidgetContents->setStyleSheet("#scorllAreaWidgetContents{background:transparent}");

	scrollArea->setWidget(scorllAreaWidgetContents);

	this->updateTimeline();
}
TimelineWidget::~TimelineWidget(){}
Event TimelineWidget::getLatestEvent() { return this->latestEvent; }
void TimelineWidget::updateSize() { scrollArea->resize(this->size()); }
void TimelineWidget::updateTimeline() {
	qDebug() << "[Info] Updating timeline";

	//clear existing objects
	if (!eventsList.isEmpty()) eventsList.clear();
	if (middleCanvas != nullptr) delete middleCanvas;
	middleCanvas = new QWidget(scorllAreaWidgetContents);
	middleCanvas->setParent(scorllAreaWidgetContents);
	middleCanvas->resize(scorllAreaWidgetContents->width() / 10 * 8, scorllAreaWidgetContents->height());
	middleCanvas->setObjectName("middleCanvas");

	// Time operations
	QDateTime currentDatetime = QDateTime::fromString(QDateTime::currentDateTime().toString(Qt::ISODate),Qt::ISODate); // ignoring msecs
	//QDateTime currentDatetime = QDateTime(QDate(2022, 11, 22), QTime(0, 0, 0));

	// Database operations
	EventDBHandler handle;
	handle.connect(QString("../EunomiaMain/events.db"));
	eventsList = handle.readEventsRemaining(currentDatetime);
	std::sort(eventsList.begin(), eventsList.end(), [&](const Event& lhs, const Event& rhs) -> bool {
		return lhs.getBeginTime() < rhs.getBeginTime();
		});
	handle.disconnect();
	latestEvent = eventsList.isEmpty() ? Event() : eventsList[0];
	if (currentDatetime == latestEvent.getBeginTime()) {
		eventsList.removeAt(0);
		qDebug() << "[Info] on first event, removing.";
	}

	int hourIterator = 0;
	int heightIndex = 0;
	for (auto each : eventsList) {
		int hourOfEvent = each.getBeginTime().toString("hh").toInt();
		if (hourOfEvent>hourIterator) {
			QWidget* outerLabel = new QWidget(middleCanvas);
			outerLabel->resize(middleCanvas->width(), middleCanvas->screen()->size().height() / 24);
			outerLabel->move(0, heightIndex * 20);
			QLabel* onHourLabel = new QLabel(outerLabel);
			onHourLabel->setParent(outerLabel);
			onHourLabel->resize(outerLabel->width(), outerLabel->height() / 2);
			onHourLabel->move(0, outerLabel->height() / 5 * 2);
			onHourLabel->setAlignment(Qt::AlignLeft | Qt::AlignBottom);
			onHourLabel->setText(QString::number(hourOfEvent) + QString("时"));
			onHourLabel->setFont(QFont("Microsoft YaHei UI", outerLabel->height() / 4, QFont::Normal));
			hourIterator = hourOfEvent;
			heightIndex += 3;
		}
		EventWidget* event = new EventWidget(middleCanvas, each);
		event->move(0, heightIndex * 20);
		heightIndex += 4;
	}
	scorllAreaWidgetContents->resize(this->width(), heightIndex * 20);
	middleCanvas->resize(scorllAreaWidgetContents->width() / 10 * 8, heightIndex * 20);
	middleCanvas->move(scorllAreaWidgetContents->width() / 10 * 1, 0);
	middleCanvas->show();
	scrollArea->resize(this->size());
}
void TimelineWidget::validLatestEvent() {
	if (latestEvent.isValid()) {
		if (QDateTime::currentDateTime() >= latestEvent.getBeginTime()) {
			emit onEvent(latestEvent);
			qDebug() << "[Info] An event was raised.";
		}
		if (QDateTime::fromString(QDateTime::currentDateTime().addSecs(300).toString(Qt::ISODate),Qt::ISODate) == latestEvent.getBeginTime()) {
			emit upcomingEvent(latestEvent);
			qDebug() << "[Info] An event is upcoming.";
		}
	}
	else qDebug() << "[Info] No upcoming event.";
}

EventWidget::EventWidget(QWidget* parent, Event event):
	selfEvent(event)
{
	QString defaultColor("#CCCCCC"); //reserved
	this->setParent(parent);
	this->resize(parent->width(), parent->screen()->size().height() / 18);
	QWidget* eventMain = new QWidget(this);
	eventMain->setObjectName("eventMain");
	eventMain->setParent(this);
	eventMain->resize(this->width() - this->height() / 10, this->height()/10*9);
	eventMain->move(this->height() / 20, this->height() / 20);
	QGraphicsDropShadowEffect* shadowEffect = new QGraphicsDropShadowEffect(eventMain);
	shadowEffect->setOffset(0, 0);
	shadowEffect->setColor(Qt::darkGray);
	shadowEffect->setBlurRadius(this->height() / 10);
	eventMain->setGraphicsEffect(shadowEffect);
	if (!selfEvent.isColorValid()) selfEvent.setColor(QColor(defaultColor));
	int colorVal = ((selfEvent.getColor().red() & 0xffu) << 16) | ((selfEvent.getColor().green() & 0xffu) << 8) | (selfEvent.getColor().blue() & 0xffu);
	int darkerVal = colorVal - 0x0C0C0C;
	eventMain->setStyleSheet(QString("QWidget#eventMain{background-color:qlineargradient(x1:0, y1:0, x2:0, y2:1, stop:0#") + QString::number(darkerVal, 16) + QString(",stop:0.15#") + QString::number(colorVal, 16) + QString(",stop:0.85#") + QString::number(colorVal, 16) + QString(", stop:1#") + QString::number(darkerVal, 16) + QString("); border-radius:") + QString::number(this->height() / 8) + QString("px;border:1px solid#") + QString::number(colorVal - 0x404040, 16) + QString(";}"));
	QLabel* timePart = new QLabel(eventMain);
	timePart->setParent(eventMain);
	timePart->resize(eventMain->width() / 3, eventMain->height());
	timePart->setAlignment(Qt::AlignVCenter | Qt::AlignHCenter);
	timePart->setText(selfEvent.getBeginTime().toString("hh:mm"));
	timePart->setFont(QFont("Consolas", this->height() / 5, QFont::Bold));
	QLabel* namePart = new QLabel(eventMain);
	namePart->setParent(eventMain);
	namePart->resize(eventMain->width() / 12 * 7, eventMain->height());
	namePart->move(eventMain->width() / 3 * 1, 0);
	namePart->setAlignment(Qt::AlignVCenter | Qt::AlignLeft);
	namePart->setWordWrap(true);
	namePart->setText(selfEvent.getName());
	namePart->setFont(QFont("Microsoft YaHei UI", this->height() / 5, QFont::Normal));

	QPushButton* button = new QPushButton(this);
	button->setParent(this);
	button->resize(eventMain->size());
	button->setObjectName("eventButton");
	button->setStyleSheet("#eventButton{background:transparent}");
	connect(button, &QPushButton::clicked, this, [&]() {Window* window = new Window(selfEvent.getID()); window->show(); });
}
EventWidget::~EventWidget() {}

SloganWidget::SloganWidget(QWidget* parent) {
	// Read json
	QFile file("../EunomiaMain/slogans.json");
	if (!file.open(QFile::ReadOnly | QFile::Text)) {
		qDebug() << "[Error] Can't read slogans.json.";
		sloganSeed = -1;
	}
	QString jsonString = QString::fromUtf8(file.readAll());
	file.close();
	// Resolve json
	QJsonParseError jsonError;
	QJsonDocument jsonDocument = QJsonDocument::fromJson(jsonString.toUtf8(), &jsonError);
	if (jsonError.error != QJsonParseError::NoError || jsonDocument.isNull()) {
		qDebug() << "[Error] Can't resolve json file." << jsonError.error;
		sloganSeed = -1;
	}
	QJsonArray slogansArray = jsonDocument.array();
	for (auto item : slogansArray)
		slogansList.append(qMakePair(item.toObject().value("slogan").toString(), item.toObject().value("author").toString()));

	// Init Widget
	this->setParent(parent);
	this->resize(parent->size());
	areaSlogan = new QLabel(this);
	areaSlogan->setParent(this);
	areaSlogan->resize(parent->size().width() / 8 * 6, parent->size().height() / 5 * 2);
	areaSlogan->move(parent->size().width() / 8 * 1, parent->size().height() / 5 * 1);
	areaSlogan->setAlignment(Qt::AlignLeft | Qt::AlignTop);
	areaSlogan->setWordWrap(true);
	areaSlogan->setFont(QFont("Microsoft YaHei UI", parent->size().width() / 30, QFont::Normal));
	areaAuthor = new QLabel(this);
	areaAuthor->setParent(this);
	areaAuthor->resize(parent->size().width() / 8 * 6, parent->size().height() / 5 * 1);
	areaAuthor->move(parent->size().width() / 8 * 1, parent->size().height() / 5 * 3);
	areaAuthor->setAlignment(Qt::AlignRight | Qt::AlignBottom);
	areaAuthor->setFont(QFont("Microsoft YaHei UI", parent->size().width() / 30, QFont::Normal));
	
	button = new QPushButton(this);
	button->setParent(this);
	button->resize(parent->size());
	button->setObjectName("sloganButton");
	button->setStyleSheet("#sloganButton{background:transparent}");
	connect(button, &QPushButton::clicked, this, &SloganWidget::changeSlogan);

	// Update Widget
	changeSlogan();
}
SloganWidget::~SloganWidget(){}
void SloganWidget::changeSlogan() {
	if (sloganSeed == -1)
		sloganDisplay = qMakePair(QString("为什么读不到文件呢？为什么呢？为什么呢？"), QString("Pulsaris"));
	else {
		sloganSeed = QRandomGenerator::global()->bounded(slogansList.size());
		sloganDisplay = slogansList[sloganSeed];
	}
	areaSlogan->setText(QString(u8"「") + sloganDisplay.first + QString(u8"」"));
	areaAuthor->setText(QString(u8"——") + sloganDisplay.second);
}

TimerWidget::TimerWidget(QFrame* parent, Event event) {
	this->setObjectName("timerWidget");
	this->setParent(parent);
	this->resize(parent->size());
	QFrame* areaTimer = new QFrame(this);
	areaTimer->setParent(this);
	areaTimer->resize(this->width(), this->height() / 32 * 12);
	areaTimer->move(0, this->height() / 32 * 3);
	CountdownTimerBg cdTimerBg = new CountdownTimerBg(areaTimer);
	cdTimer = new CountdownTimer(event.getDuration(), areaTimer);
	connect(cdTimer, &CountdownTimer::timeIsUp, this, &TimerWidget::on_cdTimer_timeIsUp);
	QFrame* areaLabel = new QFrame(this);
	areaLabel->setParent(this);
	areaLabel->resize(this->width() / 10 * 8, this->height() / 32 * 16);
	areaLabel->move(this->width() / 10 * 1, this->height() / 32 * 16);
	title = new QLabel(areaLabel);
	title->setParent(areaLabel);
	title->resize(areaLabel->width(), areaLabel->height() / 16 * 3);
	title->setAlignment(Qt::AlignLeft | Qt::AlignBottom);
	title->setFont(QFont("Microsoft YaHei UI", areaLabel->size().width() / 20, QFont::Bold));
	title->setText(event.getName());
	discription = new QLabel(areaLabel);
	discription->setParent(areaLabel);
	discription->resize(areaLabel->width(), areaLabel->height() / 16 * 12);
	discription->move(0, areaLabel->height() / 16 * 4);
	discription->setAlignment(Qt::AlignLeft | Qt::AlignTop);
	discription->setFont(QFont("Microsoft YaHei UI", areaLabel->size().width() / 30, QFont::Normal));
	discription->setWordWrap(true);
	discription->setText(QString("       ") + (event.getDiscription() == QString() ? QString("该事件没有描述信息") : event.getDiscription()));
}
TimerWidget::~TimerWidget(){}
void TimerWidget::on_cdTimer_timeIsUp() { emit this->timeIsUp(); }
void TimerWidget::startCD() {
	this->cdTimer->start();
}

SettingWindow::SettingWindow(){
	this->setWindowTitle("设置");
	this->setWindowIcon(QIcon("../EunomiaMain/eunomia.ico"));
	this->resize(300, 150);
	QFrame* outerFrame = new QFrame(this);
	outerFrame->setParent(this);
	outerFrame->resize(240, this->height());
	outerFrame->move(30, 0);
	QLabel* themeLabel = new QLabel(tr("主题："));
	QStringList themesList;
	QDir dir("../EunomiaMain/themes/");
	dir.setFilter(QDir::Dirs);
	foreach(QFileInfo dirName, dir.entryInfoList()) {
		if (dirName.fileName() == "." || dirName.fileName() == "..") continue;
		themesList << dirName.completeBaseName();
	}
	QComboBox* themePicker = new QComboBox(outerFrame);
	themePicker->addItems(themesList);
	themePicker->setCurrentIndex(themesList.indexOf(EunomiaSettings::SETTING_CONTENT.value("theme").toString()));
	const QString QCBQSS1 = "QComboBox{background: #FFFFFF; border: 1px solid #C0C4CC; border-radius: 4px; font: 20px \"Consolas\"; color: #303133; padding-left:20px; outline:none;}";
	const QString QCBQSS2 = "QComboBox::drop-down{ border:none; margin-right:25px; outline:none;}";
	const QString QCBQSS3 = "QComboBox::down-arrow{ width:25px; height:25px; outline:none; border-image: url(../EunomiaMain/icons/arrow-down.png);}";
	const QString QCBQSS4 = "QComboBox::down-arrow:on{ width:25px; height:25px; outline:none; border-image: url(../EunomiaMain/icons/arrow-up.png);}";
	const QString QCBQSS5 = "QComboBox QAbstractItemView{ background: #FFFFFF; border: 1px solid rgba(192,196,204,1); border-radius: 4px; font: 20px \"Consolas\"; color: #303133; padding-left:-20px; outline:none;}";
	const QString QCBQSS6 = "QComboBox QAbstractItemView::item{ height:30px; background-color: rgb(255,255,255); color: rgb(52,52,52); outline:none;}";
	const QString QCBQSS7 = "QComboBox QAbstractItemView::item:selected{ background-color: rgba(0, 120,215,1); color:rgb(255,255,255); outline:none;}";
	themePicker->setStyleSheet(QCBQSS1 + QCBQSS2 + QCBQSS3 + QCBQSS4 + QCBQSS5 + QCBQSS6 + QCBQSS7);
	QListView* view = new QListView(this);
	themePicker->setView(view);
	connect(themePicker, &QComboBox::currentTextChanged, this, [&](const QString& text) {
		QJsonValueRef themeValueRef = EunomiaSettings::SETTING_CONTENT.find("theme").value();
		themeValueRef = text;
		QJsonDocument jsonDocument;
		jsonDocument.setObject(EunomiaSettings::SETTING_CONTENT);
		QFile file;
		file.setFileName("../EunomiaMain/settings.json");
		if (!file.open(QFile::WriteOnly | QIODevice::Text)) {
			qDebug() << "[Error] Can't read settings.json.";
		}
		file.write(jsonDocument.toJson());
		file.close();
		});

	QGridLayout* settingLayout = new QGridLayout(outerFrame);
	settingLayout->setColumnStretch(0, 1);
	settingLayout->setColumnStretch(1, 4);
	settingLayout->addWidget(themeLabel, 0, 0);
	settingLayout->addWidget(themePicker, 0, 1);
	outerFrame->setLayout(settingLayout);
}