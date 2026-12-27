#pragma once
#include <QString>
#include <QStringList>
#include <QVector>
#include "types/MemTypes.h"

namespace mem {
namespace cfgdetail {

const QStringList& knownKeys();
SourceError settingErr(const Design& d, const QString& file,
                       const QString& key, const QString& cause,
                       const QString& action);
bool parseModule(const Design& d, const QString& file, Config& cfg,
                 QVector<SourceError>& errors);
bool parseType(const Design& d, const QString& file, Config& cfg,
               QVector<SourceError>& errors);
bool parseDepth(const Design& d, const QString& file, Config& cfg,
                QVector<SourceError>& errors);
bool parseWidth(const Design& d, const QString& file, Config& cfg,
                QVector<SourceError>& errors);
bool parseSizes(const Design& d, const QString& file, Config& cfg,
                QVector<SourceError>& errors);
bool parseInitPath(const Design& d, const QString& file, Config& cfg,
                   QVector<SourceError>& errors);
bool parseOptions(const Design& d, const QString& file, Config& cfg,
                  QVector<SourceError>& errors);

}  // namespace cfgdetail
}  // namespace mem
