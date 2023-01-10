#pragma once
#ifndef EUNOMIAUTILS_H
#define EUNOMIAUTILS_H

#define _EUNOMIA_UTILS_H_VERSION_ 1.1
#include <QtSql/QSqlDatabase> //DBHandler
#include <QtSql/QSqlQuery>    //DBHandler
#include <QtSql/QSqlError>    //DBHandler
#include <QList>              //DBHandler
#include <QDateTime>          //Event Course
#include <QColor>             //Event Course

class Event {
	friend class EventDBHandler;
public:
	explicit Event();
	explicit Event(QString name, QDateTime timeBegin, QDateTime timeEnd);

	bool isValid();
	QString toString();

	//setters
	void setName(QString name);
	void setBeginTime(QDateTime timeBegin);
	void setEndTime(QDateTime timeEnd);
	void setColor(QColor color);
	void setDiscription(QString description);

	//getters
	int getID() const;
	QString getName() const;
	QDateTime getBeginTime() const;
	QDateTime getEndTime() const;
	QTime getDuration() const;
	bool isColorValid() const;
	QColor getColor() const;
	QString getDiscription() const;

private:
	void setID(unsigned int id);
	unsigned int id = 0U;
	QString name = QString();
	QDateTime timeBegin = QDateTime();
	QDateTime timeEnd = QDateTime();
	QColor color = QColor();
	QString description = QString();
};

class EventDBHandler {
public:
	bool connect(QString dbName);
	void disconnect();
	QString getLastError();

	QList<Event> readAllEvents();
	QList<Event> readEventsOfMonth(QDate date);
	QList<Event> readEventsOfWeek(QDate date);
	QList<Event> readEventsOfDay(QDate date);
	QList<Event> readEventsRemaining(QDateTime datetime);
	Event readEventByID(unsigned int id);

	bool addEvent(Event& event);
	bool modifyEvent(unsigned int id, Event& event);
	bool deleteEvent(unsigned int id);

private:
	QSqlDatabase database;
	QString errorMessage;
};

class Course;

class CourseDBHandler;

#endif // !EUNOMIAUTILS_H