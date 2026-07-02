#include "problem.h"

#include <QJsonObject>
#include <QJsonValue>
#include <QByteArray>
#include <QSettings>
#include <QStringList>
#include <QVariant>
#include <QRegularExpression>

namespace DJ {
namespace Model {
namespace {
int jsonScoreValue(QJsonValue value, int defaultScore) {
    bool ok = false;
    if (value.isUndefined() || value.isNull()) {
        return defaultScore;
    }
    if (value.isDouble()) {
        return value.toInt(defaultScore);
    }

    int score = value.toString().toInt(&ok);
    return ok ? score : defaultScore;
}

int scoreFromName(QString name, int defaultScore) {
    QRegularExpression regex("(\\d+)\\s+points?", QRegularExpression::CaseInsensitiveOption);
    QRegularExpressionMatch match = regex.match(name);
    if (!match.hasMatch()) {
        return defaultScore;
    }

    bool ok = false;
    int score = match.captured(1).toInt(&ok);
    return ok ? score : defaultScore;
}

int inferredScore(QString id, QString shortname, QString name, int defaultScore) {
    QStringList keys;
    keys << shortname << id << name;

    foreach (QString key, keys) {
        key = key.trimmed();
        if (key.endsWith("1")) {
            return 2;
        }
        if (key.endsWith("2")) {
            return 5;
        }
        if (key.endsWith("3")) {
            return 10;
        }
    }

    return defaultScore;
}

int configuredScore(QString id, QString shortname, QString name, int defaultScore) {
    QVariant setting = QSettings().value("problemScores");
    QStringList entries = setting.toStringList();
    QString raw = setting.toString();
    QByteArray envScores = qgetenv("DOMJURA_PROBLEM_SCORES");
    if (!envScores.isEmpty()) {
        raw.append(',');
        raw.append(QString::fromUtf8(envScores));
    }
    if (!raw.isEmpty()) {
        raw.replace(';', ',');
        entries.append(raw.split(',', Qt::SkipEmptyParts));
    }

    foreach (QString entry, entries) {
        entry = entry.trimmed();
        int separator = entry.indexOf('=');
        if (separator < 0) {
            separator = entry.indexOf(':');
        }
        if (separator < 0) {
            continue;
        }

        QString key = entry.left(separator).trimmed();
        QString value = entry.mid(separator + 1).trimmed();
        bool ok = false;
        int score = value.toInt(&ok);
        if (ok && (key == id || key == shortname || key == name)) {
            return score;
        }
    }

    return defaultScore;
}
} // namespace

Problem::Problem(QJsonObject problem, QObject *parent) : QObject(parent) {
    this->id = problem.value("id").toString();
    this->name = problem.value("name").toString("UNKNOWN");
    this->shortname = problem.value("short_name").toString("?");
    this->color = problem.value("color").toString();
    this->rgb = problem.value("rgb").toString();

    int apiScore = jsonScoreValue(problem.value("points"), -1);
    apiScore = jsonScoreValue(problem.value("score"), apiScore);
    int defaultScore = scoreFromName(this->name, inferredScore(this->id, this->shortname, this->name, 1));
    if (apiScore >= 0) {
        defaultScore = apiScore;
    }
    this->score = configuredScore(this->id, this->shortname, this->name, defaultScore);
}

QString Problem::getId() {
    return this->id;
}

QString Problem::getName() {
    return this->name;
}

QString Problem::getShortName() {
    return this->shortname;
}

QString Problem::getColor() {
    return this->color;
}

QString Problem::getRGB() {
    return this->rgb;
}

int Problem::getScore() {
    return this->score;
}

QString Problem::toString() {
    QString s;
    s += "       id  = " + this->id + "\n";
    s += "     name  = " + this->name + "\n";
    s += "shortname  = " + this->shortname + "\n";
    s += "    color  = " + this->color + "\n";
    s += "    rgb    = " + this->rgb + "\n";
    s += "    score  = " + QString::number(this->score) + "\n";
    return s;
}
}
}
