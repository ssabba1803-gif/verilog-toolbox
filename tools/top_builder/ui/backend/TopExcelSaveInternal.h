#pragma once
#include <QString>
#include "types/BuildResult.h"

namespace topsave {
namespace saveutil {

QString sourcePathOf(const top::BuildResult& last, const QString& folder,
                     const QString& file);
QString failureText(const QString& fileName, const QString& err);
QString targetForFile(const QString& spec, bool asCopy, int fileCount,
                      const QString& sourcePath, const QString& fileName);

}  // namespace saveutil
}  // namespace topsave
