#include "../EunomiaUtils/EunomiaUtils.h"
#define _EUNOMIA_UTILS_CPP_VERSION_ 1.1

Event::Event() {}
Event::Event(QString name, QDateTime timeBegin, QDateTime timeEnd) :name(name), timeBegin(timeBegin), timeEnd(timeEnd) {}

void Event::setID(unsigned int id) { this->id = id; }
void Event::setName(QString name) { this->name = name; }
void Event::setBeginTime(QDateTime timeBegin) { this->timeBegin = timeBegin; }
void Event::setEndTime(QDateTime timeEnd) { this->timeEnd = timeEnd; }
void Event::setColor(QColor color) { this->color = color; }
void Event::setDiscription(QString description) { this->description = description; }

int Event::getID() const { return this->id; }
QString Event::getName() const { return this->name; }
QDateTime Event::getBeginTime() const { return this->timeBegin; }
QDateTime Event::getEndTime() const { return this->timeEnd; }
bool Event::isColorValid() const { return this->color.isValid(); }
QColor Event::getColor() const { return this->color; }
QString Event::getDiscription() const { return this->description; }
QTime Event::getDuration() const { return QTime::fromMSecsSinceStartOfDay(timeBegin.msecsTo(timeEnd)); }

QString Event::toString() { return QString("ID: ") + QString::number(id) + QString(", '") + name + QString("' from ") + timeBegin.toString(Qt::ISODate) + QString(" to ") + timeEnd.toString(Qt::ISODate); }
bool Event::isValid() {
    if (name == QString() || timeBegin == QDateTime() || timeEnd == QDateTime()) return false;
    else return true;
}

bool EventDBHandler::connect(QString dbName) {
    Q_ASSERT(_EUNOMIA_UTILS_CPP_VERSION_ == _EUNOMIA_UTILS_H_VERSION_);
    // 存在旧的链接时，使用旧链接
    if (QSqlDatabase::contains("qt_sql_default_connection")){
        database = QSqlDatabase::database("qt_sql_default_connection");
    }
    else{
        // 建立和SQlite数据库的连接
        database = QSqlDatabase::addDatabase("QSQLITE");
        // 设置数据库文件的名字
        database.setDatabaseName(dbName);
    }
    if (!database.open()){
        errorMessage = "[Error] Failed to open database. " + database.lastError().text();
        return false;
    }
    else {
        QSqlQuery sqlQuery;
        sqlQuery.prepare("CREATE TABLE IF NOT EXISTS events (event_id INTEGER PRIMARY KEY AUTOINCREMENT UNIQUE NOT NULL, event_name TEXT, event_begin_time DATETIME, event_end_time DATETIME, event_description TEXT CHECK(length(event_description) >= 0 AND length(event_description) <= 255), event_color TEXT )");
        if (!sqlQuery.exec()) {
            errorMessage = "[Error] Failed to create new table. " + sqlQuery.lastError().text();
            return false;
        }
        return true;
    }
}
void EventDBHandler::disconnect() { database.close(); }
QString EventDBHandler::getLastError() { return errorMessage; }

QList<Event> EventDBHandler::readAllEvents() {
    QList<Event> eventsList;
    QSqlQuery sqlQuery;
    sqlQuery.prepare("SELECT * FROM events");
    if (!sqlQuery.exec()){
        errorMessage = "[Error] Failed to read all events. " + sqlQuery.lastError().text();
    }
    else{
        while (sqlQuery.next()){
            Event temp(sqlQuery.value(1).toString(), QDateTime::fromString(sqlQuery.value(2).toString(), Qt::ISODate), QDateTime::fromString(sqlQuery.value(3).toString(), Qt::ISODate));
            temp.setID(sqlQuery.value(0).toUInt());
            temp.setDiscription(sqlQuery.value(4).toString());
            if (sqlQuery.value(5).toString().startsWith('#')) temp.setColor(QColor(sqlQuery.value(5).toString()));
            eventsList.append(temp);
        }
    }
    return eventsList;
}
QList<Event> EventDBHandler::readEventsOfMonth(QDate date) {
    QList<Event> eventsList;
    QSqlQuery sqlQuery;
    sqlQuery.prepare("SELECT * FROM events WHERE event_begin_time >= :dateBegin AND event_end_time < :dateEnd");
    sqlQuery.bindValue(":dateBegin", date.toString("yyyy-MM")+QString("-01"));
    sqlQuery.bindValue(":dateEnd", date.addMonths(1).toString("yyyy-MM") + QString("-01"));
    if (!sqlQuery.exec()) {
        errorMessage = "[Error] Failed to read events. " + sqlQuery.lastError().text();
    }
    else {
        while (sqlQuery.next()) {
            Event temp(sqlQuery.value(1).toString(), QDateTime::fromString(sqlQuery.value(2).toString(), Qt::ISODate), QDateTime::fromString(sqlQuery.value(3).toString(), Qt::ISODate));
            temp.setID(sqlQuery.value(0).toUInt());
            temp.setDiscription(sqlQuery.value(4).toString());
            if (sqlQuery.value(5).toString().startsWith('#')) temp.setColor(QColor(sqlQuery.value(5).toString()));
            eventsList.append(temp);
        }
    }
    return eventsList;
}
QList<Event> EventDBHandler::readEventsOfWeek(QDate date) {
    QList<Event> eventsList;
    QSqlQuery sqlQuery;
    sqlQuery.prepare("SELECT * FROM events WHERE event_begin_time >= :dateBegin AND event_end_time < :dateEnd");
    sqlQuery.bindValue(":dateBegin", date.addDays(1-date.dayOfWeek()).toString("yyyy-MM-dd"));
    sqlQuery.bindValue(":dateEnd", date.addDays(8-date.dayOfWeek()).toString("yyyy-MM-dd"));
    if (!sqlQuery.exec()) {
        errorMessage = "[Error] Failed to read events. " + sqlQuery.lastError().text();
    }
    else {
        while (sqlQuery.next()) {
            Event temp(sqlQuery.value(1).toString(), QDateTime::fromString(sqlQuery.value(2).toString(), Qt::ISODate), QDateTime::fromString(sqlQuery.value(3).toString(), Qt::ISODate));
            temp.setID(sqlQuery.value(0).toUInt());
            temp.setDiscription(sqlQuery.value(4).toString());
            if (sqlQuery.value(5).toString().startsWith('#')) temp.setColor(QColor(sqlQuery.value(5).toString()));
            eventsList.append(temp);
        }
    }
    return eventsList;
}
QList<Event> EventDBHandler::readEventsOfDay(QDate date) {
    QList<Event> eventsList;
    QSqlQuery sqlQuery;
    sqlQuery.prepare("SELECT * FROM events WHERE event_begin_time >= :dateBegin AND event_end_time < :dateEnd");
    sqlQuery.bindValue(":dateBegin", date.toString("yyyy-MM-dd"));
    sqlQuery.bindValue(":dateEnd", date.addDays(1).toString("yyyy-MM-dd"));
    if (!sqlQuery.exec()) {
        errorMessage = "[Error] Failed to read events. " + sqlQuery.lastError().text();
    }
    else {
        while (sqlQuery.next()) {
            Event temp(sqlQuery.value(1).toString(), QDateTime::fromString(sqlQuery.value(2).toString(), Qt::ISODate), QDateTime::fromString(sqlQuery.value(3).toString(), Qt::ISODate));
            temp.setID(sqlQuery.value(0).toUInt());
            temp.setDiscription(sqlQuery.value(4).toString());
            if (sqlQuery.value(5).toString().startsWith('#')) temp.setColor(QColor(sqlQuery.value(5).toString()));
            eventsList.append(temp);
        }
    }
    return eventsList;
}
QList<Event> EventDBHandler::readEventsRemaining(QDateTime datetime) {
    QList<Event> eventsList;
    QSqlQuery sqlQuery;
    sqlQuery.prepare("SELECT * FROM events WHERE event_begin_time >= :dateBegin AND event_end_time < :dateEnd");
    sqlQuery.bindValue(":dateBegin", datetime.toString(Qt::ISODate));
    sqlQuery.bindValue(":dateEnd", QDateTime(QDate::fromString(datetime.addDays(1).toString("yyyy-MM-dd"), "yyyy-MM-dd"), QTime(0, 0, 0)).toString(Qt::ISODate));
    if (!sqlQuery.exec()) {
        errorMessage = "[Error] Failed to read events. " + sqlQuery.lastError().text();
    }
    else {
        while (sqlQuery.next()) {
            Event temp(sqlQuery.value(1).toString(), QDateTime::fromString(sqlQuery.value(2).toString(), Qt::ISODate), QDateTime::fromString(sqlQuery.value(3).toString(), Qt::ISODate));
            temp.setID(sqlQuery.value(0).toUInt());
            temp.setDiscription(sqlQuery.value(4).toString());
            if (sqlQuery.value(5).toString().startsWith('#')) temp.setColor(QColor(sqlQuery.value(5).toString()));
            eventsList.append(temp);
        }
    }
    return eventsList;
}
Event EventDBHandler::readEventByID(unsigned int id) {
    Event event;
    QSqlQuery sqlQuery;
    sqlQuery.prepare("SELECT * FROM events WHERE event_id = :id");
    sqlQuery.bindValue(":id", id);
    if (!sqlQuery.exec()) {
        errorMessage = "[Error] Failed to read event. " + sqlQuery.lastError().text();
    }
    else {
        if (sqlQuery.next()) {
            event = Event(sqlQuery.value(1).toString(), QDateTime::fromString(sqlQuery.value(2).toString(), Qt::ISODate), QDateTime::fromString(sqlQuery.value(3).toString(), Qt::ISODate));
            event.setID(sqlQuery.value(0).toUInt());
            event.setDiscription(sqlQuery.value(4).toString());
            if (sqlQuery.value(5).toString().startsWith('#')) event.setColor(QColor(sqlQuery.value(5).toString()));
        }
    }
    return event;
}

bool EventDBHandler::addEvent(Event& event) {
    if (!event.isValid()) {
        errorMessage = "[Error] Invalid event.";
        return false;
    }
    else {
        QSqlQuery sqlQuery;
        sqlQuery.prepare("INSERT INTO events (event_name,event_begin_time,event_end_time,event_color,event_description) VALUES(:name, :timeBegin, :timeEnd, :color, :description)");
        sqlQuery.bindValue(":name", event.name);
        sqlQuery.bindValue(":timeBegin", event.timeBegin.toString(Qt::ISODate));
        sqlQuery.bindValue(":timeEnd", event.timeEnd.toString(Qt::ISODate));
        sqlQuery.bindValue(":color", event.color.isValid() ? QString("#") + QString::number(((event.color.red() & 0xffu) << 16) | ((event.color.green() & 0xffu) << 8) | (event.color.blue() & 0xffu), 16) : QString());
        sqlQuery.bindValue(":description", event.description);
        if (!sqlQuery.exec()) {
            errorMessage = "[Error] Failed to add event. " + sqlQuery.lastError().text();
            return false;
        }
        return true;
    }
}
bool EventDBHandler::modifyEvent(unsigned int id, Event& event) {
    if (!event.isValid()) {
        errorMessage = "[Error] Invalid event";
        return false;
    }
    else {
        QSqlQuery sqlQuery;
        sqlQuery.prepare("UPDATE events SET event_name=:name, event_begin_time=:timeBegin, event_end_time=:timeEnd, event_color=:color, event_description=:description WHERE event_id=:id");
        sqlQuery.bindValue(":id", id);
        sqlQuery.bindValue(":name", event.name);
        sqlQuery.bindValue(":timeBegin", event.timeBegin.toString(Qt::ISODate));
        sqlQuery.bindValue(":timeEnd", event.timeEnd.toString(Qt::ISODate));
        sqlQuery.bindValue(":color", event.color.isValid() ? (QString("#") + QString::number(((event.color.red() & 0xffu) << 16) | ((event.color.green() & 0xffu) << 8) | (event.color.blue() & 0xffu), 16)) : QVariant(QVariant::String));
        sqlQuery.bindValue(":description", event.description == QString() ? QVariant(QVariant::String) : event.description);
        if (!sqlQuery.exec()) {
            errorMessage = "[Error] Failed to update event. " + sqlQuery.lastError().text();
            return false;
        }
        return true;
    }
}
bool EventDBHandler::deleteEvent(unsigned int id) {
    QSqlQuery sqlQuery;
    sqlQuery.prepare("DELETE FROM events WHERE event_id=:id");
    sqlQuery.bindValue(":id", id);
    if (!sqlQuery.exec()) {
        errorMessage = "[Error] Failed to delete event. " + sqlQuery.lastError().text();
        return false;
    }
    return true;
}
