#pragma once
#include <QString>
#include <string>

namespace hv {
namespace slangstage {
namespace win {

bool asciiBytes(const std::string& s);
std::string toPosix(const QString& q);
QString asciiTempBase();
bool copyFileTo(const QString& from, const QString& to);
void copyHeaderFiles(const QString& origDir, const QString& stagedDir,
                     bool recursive);
std::string sourceName(const QString& origQ, int idx);

}  // namespace win
}  // namespace slangstage
}  // namespace hv
