#include "contest.h"

#include <QDebug>
#include <QStringList>

namespace DJ {
namespace Model {
namespace {
int durationToSeconds(QString duration) {
    QStringList parts = duration.split(':');
    if (parts.size() != 3) {
        return 0;
    }

    bool okHours = false;
    bool okMinutes = false;
    bool okSeconds = false;
    int hours = parts[0].toInt(&okHours);
    int minutes = parts[1].toInt(&okMinutes);
    double seconds = parts[2].toDouble(&okSeconds);
    if (!okHours || !okMinutes || !okSeconds) {
        return 0;
    }

    return hours * 3600 + minutes * 60 + static_cast<int>(seconds);
}
} // namespace

Contest::Contest(QJsonObject contest, QObject *parent) : QObject(parent) {
    this->id = contest.value("id").toString();
    this->name = contest.value("name").toString("Unknown");
    this->penaltyMinutes = contest.value("penalty_time").toInt();

    this->start_time = QDateTime::fromString(contest.value("start_time").toString(), Qt::DateFormat::ISODate);
    this->end_time = QDateTime::fromString(contest.value("end_time").toString(), Qt::DateFormat::ISODate);
    this->freeze_time = QDateTime(this->end_time);

    int freezeDurationSeconds = durationToSeconds(contest.value("scoreboard_freeze_duration").toString());
    if (freezeDurationSeconds > 0) {
        this->freeze_time = this->end_time.addSecs(-freezeDurationSeconds);
    }
}

Contest::~Contest() {

}

QString Contest::getId() {
    return this->id;
}

void Contest::setName(QString name) {
    this->name = name;
}

QDateTime Contest::getStart() {
    return this->start_time;
}

QDateTime Contest::getFreeze() {
    return this->freeze_time;
}

QDateTime Contest::getEnd() {
    return this->end_time;
}

QString Contest::getName() {
    return this->name;
}

int Contest::getPenaltyMinutes() {
    return this->penaltyMinutes;
}

QString Contest::toString() {
    QString s;
    s += "  id       = " + this->id + "\n";
    s += "  start    = " + this->start_time.toString("yyyy-MM-dd hh:mm:ss") + "\n";
    s += "  freeze   = " + this->freeze_time.toString("yyyy-MM-dd hh:mm:ss") + "\n";
    s += "  end      = " + this->end_time.toString("yyyy-MM-dd hh:mm:ss") + "\n";
    s += "  penalty  = " + QString::number(this->penaltyMinutes) + "\n";
    s += "  name     = " + this->name + "\n";
    return s;
}
}
}
